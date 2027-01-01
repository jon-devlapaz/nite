// Shared speed test. It touches the game only through engine classes and the two
// reflected functions SetHour and SetLamp, so every entry is measured by the same code.
#include "CoreMinimal.h"
#include "AssetCompilingManager.h"
#include "Dom/JsonObject.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "Framework/Application/IInputProcessor.h"
#include "Framework/Application/SlateApplication.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/HUD.h"
#include "GameFramework/PlayerController.h"
#include "HAL/IConsoleManager.h"
#include "HAL/PlatformMemory.h"
#include "Misc/CommandLine.h"
#include "Misc/CoreDelegates.h"
#include "Misc/FileHelper.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "Modules/ModuleManager.h"
#include "RHI.h"
#include "RenderTimer.h"
#include "RenderingThread.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"
#include "ShaderCompiler.h"
#include <atomic>
#include "UObject/UObjectGlobals.h"
#include "UnrealClient.h"
#if PLATFORM_MAC
#include <mach/mach.h>
#include "Mac/MacSystemIncludes.h"
#import <QuartzCore/CAMetalLayer.h>
#include <objc/runtime.h>
#endif
DEFINE_LOG_CATEGORY_STATIC(LogTrial, Display, All);
#if PLATFORM_MAC
// Unreal turns display sync back on before every present of a windowed game (MetalViewport.cpp),
// which hides any speed above the refresh rate. These make the game's Metal layer ignore that.
static void IgnoreSync(id, SEL, BOOL) {}
// How often the layer was checked, and how often sync was still on afterwards. Written to raw.json.
static std::atomic<int32> SyncChecks{0}, SyncStillOn{0};
static void FreeLayers(NSView *View)
{
    if ([View.layer isKindOfClass:[CAMetalLayer class]])
    {
        CAMetalLayer *Layer = (CAMetalLayer *)View.layer;
        UE_LOG(LogTrial, Display, TEXT("TRIAL display sync was %d, drawable %.0fx%.0f"), int(Layer.displaySyncEnabled),
               Layer.drawableSize.width, Layer.drawableSize.height);
        static Class Free = nil;
        if (!Free)
        {
            Free = objc_allocateClassPair(object_getClass(Layer), "NiteTrialLayer", 0);
            class_addMethod(Free, @selector(setDisplaySyncEnabled:), (IMP)IgnoreSync, "v@:B");
            objc_registerClassPair(Free);
        }
        if (object_getClass(Layer) != Free)
        {
            Layer.displaySyncEnabled = NO;
            object_setClass(Layer, Free);
        }
        ++SyncChecks;
        SyncStillOn += Layer.displaySyncEnabled ? 1 : 0;
        UE_LOG(LogTrial, Display, TEXT("TRIAL display sync is now %d"), int(Layer.displaySyncEnabled));
    }
    for (NSView *Child in View.subviews)
        FreeLayers(Child);
}
static void TurnOffDisplaySync()
{
    dispatch_async(dispatch_get_main_queue(), ^{
        for (NSWindow *Window in [NSApp windows])
            FreeLayers(Window.contentView);
    });
}
#endif
namespace
{
struct FKey7
{
    double T = 0, X = 0, Y = 0, Z = 0, Yaw = 0, Pitch = 0;
};
struct FLeg
{
    FString Name;
    int32 Hour = 10;
    bool Lamp = false;
    TArray<FKey7> Keys;
    double Length() const { return Keys.Num() ? Keys.Last().T : 0; }
    FKey7 At(double T) const
    {
        for (int32 I = 1; I < Keys.Num(); ++I)
            if (T <= Keys[I].T)
            {
                const FKey7 &A = Keys[I - 1], &B = Keys[I];
                const double F = FMath::Clamp((T - A.T) / FMath::Max(1e-6, B.T - A.T), 0., 1.);
                FKey7 K;
                K.T = T;
                K.X = FMath::Lerp(A.X, B.X, F);
                K.Y = FMath::Lerp(A.Y, B.Y, F);
                K.Z = FMath::Lerp(A.Z, B.Z, F);
                K.Yaw = A.Yaw + FMath::FindDeltaAngleDegrees(A.Yaw, B.Yaw) * F;
                K.Pitch = FMath::Lerp(A.Pitch, B.Pitch, F);
                return K;
            }
        return Keys.Last();
    }
};
double Footprint()
{
#if PLATFORM_MAC
    // Includes GPU allocations, which share memory with the CPU on Apple silicon.
    task_vm_info_data_t Info;
    mach_msg_type_number_t Count = TASK_VM_INFO_COUNT;
    if (task_info(mach_task_self(), TASK_VM_INFO, (task_info_t)&Info, &Count) == KERN_SUCCESS)
        return double(Info.phys_footprint) / (1024. * 1024.);
#endif
    return double(FPlatformMemory::GetStats().UsedPhysical) / (1024. * 1024.);
}
double UnixNow()
{
    return (FDateTime::UtcNow() - FDateTime(1970, 1, 1)).GetTotalSeconds();
}
bool Busy()
{
    return IsAsyncLoading() || (GShaderCompilingManager && GShaderCompilingManager->GetNumRemainingJobs() > 0) ||
           FAssetCompilingManager::Get().GetNumRemainingAssets() > 0;
}
// Swallows mouse and keyboard, so touching the Mac can't move the camera during a run.
class FQuiet : public IInputProcessor
{
  public:
    virtual void Tick(const float, FSlateApplication &, TSharedRef<ICursor>) override {}
    virtual bool HandleKeyDownEvent(FSlateApplication &, const FKeyEvent &) override { return true; }
    virtual bool HandleKeyUpEvent(FSlateApplication &, const FKeyEvent &) override { return true; }
    virtual bool HandleAnalogInputEvent(FSlateApplication &, const FAnalogInputEvent &) override { return true; }
    virtual bool HandleMouseMoveEvent(FSlateApplication &, const FPointerEvent &) override { return true; }
    virtual bool HandleMouseButtonDownEvent(FSlateApplication &, const FPointerEvent &) override { return true; }
    virtual bool HandleMouseButtonUpEvent(FSlateApplication &, const FPointerEvent &) override { return true; }
    virtual bool HandleMouseButtonDoubleClickEvent(FSlateApplication &, const FPointerEvent &) override { return true; }
    virtual bool HandleMouseWheelOrGestureEvent(FSlateApplication &, const FPointerEvent &, const FPointerEvent *) override { return true; }
};
} // namespace
class FNiteTrialModule : public IModuleInterface
{
    enum class EMode { Perf, Stills, Video, Record };
    EMode Mode = EMode::Perf;
    FString Out;
    TArray<FLeg> Legs, Views;
    TSharedRef<FJsonObject> Result = MakeShared<FJsonObject>();
    TArray<TSharedPtr<FJsonValue>> Measured, Recorded;
    FDelegateHandle TickHandle, AfterHandle, FrameHandle, RenderHandle;
    TSharedPtr<FQuiet> Quiet;
    FVector WantPlace = FVector::ZeroVector;
    FRotator WantView = FRotator::ZeroRotator;
    int32 Disturbed = 0, WrongSize = 0;
    bool Aimed = false;
    bool Ready = false, Sampling = false, Done = false, Placed = false;
    double IdleSince = 0, LegStart = 0, LastFrame = 0, MemoryNext = 0, PeakMemory = 0, RecordNext = 0;
    double ScaleMin = 1e9, LateCompile = 0;
    int32 Leg = 0, Pass = 0, Shot = 0, LastShot = -1, StartFrame = 0;
    TArray<float> Frames;
    // Render thread intervals, and the work done per frame whatever the display is doing.
    TArray<float> RenderFrames, GpuWork, GameWork, RenderWork;
    std::atomic<bool> RenderSampling{false};
    double LastRender = 0;
    // Stills and video start at a fixed world time, so wind and idle motion match between versions.
    static constexpr double Anchor = 90, ViewHold = 6;

  public:
    void StartupModule() override
    {
        FString Name, Route;
        const TCHAR *Cmd = FCommandLine::Get();
        if (!FParse::Value(Cmd, TEXT("NiteTrial="), Name) || !FParse::Value(Cmd, TEXT("TrialOut="), Out))
            return;
        Mode = Name == TEXT("stills") ? EMode::Stills : Name == TEXT("video") ? EMode::Video : Name == TEXT("record") ? EMode::Record : EMode::Perf;
        if (Mode != EMode::Record && !(FParse::Value(Cmd, TEXT("TrialRoute="), Route) && Load(Route)))
        {
            UE_LOG(LogTrial, Error, TEXT("TRIAL cannot read route %s"), *Route);
            FPlatformMisc::RequestExitWithStatus(false, 3);
            return;
        }
        TickHandle = FWorldDelegates::OnWorldPreActorTick.AddRaw(this, &FNiteTrialModule::Step);
        AfterHandle = FWorldDelegates::OnWorldPostActorTick.AddRaw(this, &FNiteTrialModule::Verify);
        FrameHandle = FCoreDelegates::OnEndFrame.AddRaw(this, &FNiteTrialModule::EndFrame);
        RenderHandle = FCoreDelegates::OnEndFrameRT.AddRaw(this, &FNiteTrialModule::EndRender);
    }
    void ShutdownModule() override
    {
        FWorldDelegates::OnWorldPreActorTick.Remove(TickHandle);
        FWorldDelegates::OnWorldPostActorTick.Remove(AfterHandle);
        FCoreDelegates::OnEndFrame.Remove(FrameHandle);
        FCoreDelegates::OnEndFrameRT.Remove(RenderHandle);
    }

  private:
    static bool ReadLegs(const FJsonObject &Root, const TCHAR *Field, TArray<FLeg> &Into)
    {
        const TArray<TSharedPtr<FJsonValue>> *Rows = nullptr;
        if (!Root.TryGetArrayField(Field, Rows))
            return false;
        for (const auto &Row : *Rows)
        {
            const auto O = Row->AsObject();
            FLeg L;
            L.Name = O->GetStringField(TEXT("name"));
            L.Hour = int32(O->GetNumberField(TEXT("hour")));
            L.Lamp = O->GetBoolField(TEXT("lamp"));
            for (const auto &Point : O->GetArrayField(TEXT("keys")))
            {
                const auto &V = Point->AsArray();
                if (V.Num() != 6)
                    return false;
                L.Keys.Add({V[0]->AsNumber(), V[1]->AsNumber(), V[2]->AsNumber(), V[3]->AsNumber(), V[4]->AsNumber(), V[5]->AsNumber()});
            }
            if (!L.Keys.Num())
                return false;
            Into.Add(L);
        }
        return Into.Num() > 0;
    }
    bool Load(const FString &File)
    {
        FString Text;
        TSharedPtr<FJsonObject> Root;
        if (!FFileHelper::LoadFileToString(Text, *File) || !FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Text), Root) || !Root)
            return false;
        ReadLegs(*Root, TEXT("views"), Views);
        return ReadLegs(*Root, TEXT("legs"), Legs) && (Mode != EMode::Stills || Views.Num());
    }
    static void Call(APawn *Pawn, const TCHAR *Name, void *Params)
    {
        if (UFunction *F = Pawn->FindFunction(Name))
            Pawn->ProcessEvent(F, Params);
        else
            UE_LOG(LogTrial, Error, TEXT("TRIAL missing function %s"), Name);
    }
    static void SetHour(APawn *Pawn, int32 Hour)
    {
        struct { int32 H; } P{Hour};
        Call(Pawn, TEXT("SetHour"), &P);
    }
    static void SetLamp(APawn *Pawn, bool On)
    {
        struct { bool On; } P{On};
        Call(Pawn, TEXT("SetLamp"), &P);
    }
    void Place(APlayerController *PC, APawn *Pawn, const FKey7 &K)
    {
        Pawn->SetActorLocation(FVector(K.X, K.Y, K.Z), false, nullptr, ETeleportType::TeleportPhysics);
        PC->SetControlRotation(FRotator(K.Pitch, K.Yaw, 0));
        WantPlace = FVector(K.X, K.Y, K.Z);
        WantView = FRotator(K.Pitch, K.Yaw, 0);
        Aimed = true;
    }
    static FIntPoint OutputSize()
    {
        return GEngine && GEngine->GameViewport && GEngine->GameViewport->Viewport ? GEngine->GameViewport->Viewport->GetSizeXY() : FIntPoint(0, 0);
    }
    // Counts frames where the game moved the camera or the window changed size after the test set them.
    void Verify(UWorld *World, ELevelTick, float)
    {
        if (Done || !Ready || !Aimed || !World || !World->IsGameWorld())
            return;
        const APlayerController *PC = World->GetFirstPlayerController();
        const APawn *Pawn = PC ? PC->GetPawn() : nullptr;
        if (!Pawn)
            return;
        Disturbed += !Pawn->GetActorLocation().Equals(WantPlace, 1.) || !PC->GetControlRotation().Equals(WantView, .05);
        WrongSize += OutputSize() != FIntPoint(2560, 1440);
    }
    void Step(UWorld *World, ELevelTick, float)
    {
        if (Done || !World || !World->IsGameWorld())
            return;
        APlayerController *PC = World->GetFirstPlayerController();
        ACharacter *Pawn = PC ? Cast<ACharacter>(PC->GetPawn()) : nullptr;
        if (!Pawn)
            return;
        if (Mode == EMode::Record)
        {
            Record(World, PC, Pawn);
            return;
        }
        if (!Quiet && FSlateApplication::IsInitialized())
        {
            Quiet = MakeShared<FQuiet>();
            FSlateApplication::Get().RegisterInputPreProcessor(Quiet, 0);
        }
        if (PC->MyHUD)
            PC->MyHUD->bShowHUD = false;
        Pawn->GetCharacterMovement()->DisableMovement();
        const double Now = FPlatformTime::Seconds();
        if (!Ready)
        {
            Place(PC, Pawn, Legs[0].Keys[0]);
            if (Busy())
                IdleSince = 0;
            else if (!IdleSince)
            {
                IdleSince = Now;
                Result->SetNumberField(TEXT("ready_unix"), UnixNow());
            }
            else if (Now - IdleSince > 2)
            {
                Ready = true;
                UE_LOG(LogTrial, Display, TEXT("TRIAL ready"));
            }
            if (!Ready)
                return;
        }
        if (Mode == EMode::Perf)
            Perf(PC, Pawn, Now);
        else
            Capture(World, PC, Pawn);
    }
    void Perf(APlayerController *PC, APawn *Pawn, double Now)
    {
        const FLeg &L = Legs[Leg];
        if (!LegStart)
        {
            LegStart = Now;
#if PLATFORM_MAC
            TurnOffDisplaySync();
#endif
            SetHour(Pawn, L.Hour);
            SetLamp(Pawn, L.Lamp);
            Sampling = Pass == 1;
            FlushRenderingCommands();
            for (TArray<float> *A : {&Frames, &RenderFrames, &GpuWork, &GameWork, &RenderWork})
                A->Reset();
            LastFrame = LastRender = 0;
            RenderSampling = Sampling;
        }
        const double T = Now - LegStart;
        Place(PC, Pawn, L.At(T));
        if (Sampling && Busy())
            LateCompile += 1;
        if (T < L.Length())
            return;
        // First pass warms caches and is not counted.
        if (Pass == 1)
        {
            RenderSampling = false;
            FlushRenderingCommands();
            auto O = MakeShared<FJsonObject>();
            O->SetStringField(TEXT("name"), L.Name);
            auto Put = [&O](const TCHAR *Field, const TArray<float> &From) {
                TArray<TSharedPtr<FJsonValue>> Values;
                for (float F : From)
                    Values.Add(MakeShared<FJsonValueNumber>(F));
                O->SetArrayField(Field, Values);
            };
            Put(TEXT("frame_ms"), Frames);
            Put(TEXT("render_frame_ms"), RenderFrames);
            Put(TEXT("gpu_work_ms"), GpuWork);
            Put(TEXT("game_work_ms"), GameWork);
            Put(TEXT("render_work_ms"), RenderWork);
            Measured.Add(MakeShared<FJsonValueObject>(O));
            ++Leg;
        }
        Sampling = false;
        Pass = 1 - Pass;
        LegStart = 0;
        if (Leg >= Legs.Num())
            Finish();
    }
    void Capture(UWorld *World, APlayerController *PC, APawn *Pawn)
    {
        const double T = World->GetTimeSeconds() - Anchor;
        const TArray<FLeg> &List = Mode == EMode::Stills ? Views : Legs;
        if (T < 0)
        {
            // Visit everything once so late shader work is finished before capture.
            const FLeg &L = List[int32((Anchor + T) / 2) % List.Num()];
            Place(PC, Pawn, L.At(L.Length() * .5));
            SetHour(Pawn, L.Hour);
            SetLamp(Pawn, L.Lamp);
            Placed = true;
            return;
        }
        if (!Placed)
        {
            UE_LOG(LogTrial, Error, TEXT("TRIAL loading passed the capture start; run again with a warm cache"));
            FPlatformMisc::RequestExitWithStatus(false, 4);
            Done = true;
            return;
        }
        if (Mode == EMode::Stills)
        {
            const int32 I = int32(T / ViewHold);
            if (I >= Views.Num())
            {
                Finish();
                return;
            }
            Place(PC, Pawn, Views[I].Keys[0]);
            SetHour(Pawn, Views[I].Hour);
            SetLamp(Pawn, Views[I].Lamp);
            if (I != LastShot && T - I * ViewHold > ViewHold - 1)
            {
                LastShot = I;
                FScreenshotRequest::RequestScreenshot(Out / FString::Printf(TEXT("still_%d_%s.png"), I + 1, *Views[I].Name), false, false);
            }
            return;
        }
        // Two settling seconds, then the leg at 30 images per second of world time.
        double Local = T;
        int32 I = 0;
        while (I < Legs.Num() && Local >= Legs[I].Length() + 2)
            Local -= Legs[I++].Length() + 2;
        if (I >= Legs.Num())
        {
            Finish();
            return;
        }
        if (I != Leg || !StartFrame)
        {
            Leg = I;
            StartFrame = 1;
            LastShot = -1;
        }
        Place(PC, Pawn, Legs[I].At(FMath::Max(0., Local - 2)));
        SetHour(Pawn, Legs[I].Hour);
        SetLamp(Pawn, Legs[I].Lamp);
        const int32 Image = FMath::FloorToInt32((Local - 2) * 30 + 1e-4);
        if (Local >= 2 && Image != LastShot)
        {
            LastShot = Image;
            FScreenshotRequest::RequestScreenshot(Out / FString::Printf(TEXT("frame_%05d.png"), Shot++), false, false);
        }
    }
    void Record(UWorld *World, APlayerController *PC, APawn *Pawn)
    {
        const double Now = World->GetTimeSeconds();
        if (Now < RecordNext)
            return;
        RecordNext = Now + .1;
        const FVector P = Pawn->GetActorLocation();
        const FRotator R = PC->GetControlRotation();
        TArray<TSharedPtr<FJsonValue>> K;
        for (double V : {Now, P.X, P.Y, P.Z, double(R.Yaw), double(FRotator::NormalizeAxis(R.Pitch))})
            K.Add(MakeShared<FJsonValueNumber>(V));
        Recorded.Add(MakeShared<FJsonValueArray>(K));
        if (Recorded.Num() % 10 == 0)
        {
            Result->SetArrayField(TEXT("keys"), Recorded);
            Write();
        }
    }
    void EndRender()
    {
        if (!RenderSampling)
            return;
        const double Now = FPlatformTime::Seconds();
        if (LastRender)
            RenderFrames.Add(float((Now - LastRender) * 1000));
        LastRender = Now;
    }
    void EndFrame()
    {
        if (Done || !Ready || Mode != EMode::Perf)
            return;
        const double Now = FPlatformTime::Seconds();
        if (Sampling)
        {
            if (LastFrame)
            {
                Frames.Add(float((Now - LastFrame) * 1000));
                GpuWork.Add(FPlatformTime::ToMilliseconds(RHIGetGPUFrameCycles()));
                GameWork.Add(FPlatformTime::ToMilliseconds(GGameThreadTime));
                RenderWork.Add(FPlatformTime::ToMilliseconds(GRenderThreadTime));
            }
            LastFrame = Now;
        }
        if (Now > MemoryNext)
        {
            MemoryNext = Now + .25;
            PeakMemory = FMath::Max(PeakMemory, Footprint());
        }
        static IConsoleVariable *Scale = IConsoleManager::Get().FindConsoleVariable(TEXT("r.ScreenPercentage"));
        if (Scale)
            ScaleMin = FMath::Min(ScaleMin, double(Scale->GetFloat()));
    }
    static double CVar(const TCHAR *Name)
    {
        const IConsoleVariable *V = IConsoleManager::Get().FindConsoleVariable(Name);
        return V ? V->GetFloat() : -1;
    }
    void Finish()
    {
        Done = true;
#if PLATFORM_MAC
        if (Mode == EMode::Perf)
            TurnOffDisplaySync(); // Logs the state once more at the end of the run.
        Result->SetNumberField(TEXT("display_sync_checks"), SyncChecks.load());
        Result->SetNumberField(TEXT("display_sync_still_on"), SyncStillOn.load());
#endif
        const FIntPoint Size = OutputSize();
        Result->SetNumberField(TEXT("disturbed_frames"), Disturbed);
        Result->SetNumberField(TEXT("wrong_size_frames"), WrongSize);
        Result->SetNumberField(TEXT("width"), Size.X);
        Result->SetNumberField(TEXT("height"), Size.Y);
        Result->SetNumberField(TEXT("screen_percentage_min"), Mode == EMode::Perf ? ScaleMin : CVar(TEXT("r.ScreenPercentage")));
        Result->SetNumberField(TEXT("secondary_percentage"), CVar(TEXT("r.SecondaryScreenPercentage.GameViewport")));
        Result->SetNumberField(TEXT("dynamic_resolution"), CVar(TEXT("r.DynamicRes.OperationMode")));
        Result->SetNumberField(TEXT("vsync"), CVar(TEXT("r.VSync")));
        Result->SetNumberField(TEXT("max_fps"), CVar(TEXT("t.MaxFPS")));
        Result->SetNumberField(TEXT("peak_memory_mb"), PeakMemory);
        Result->SetNumberField(TEXT("frames_while_compiling"), LateCompile);
        Result->SetArrayField(TEXT("legs"), Measured);
        Result->SetBoolField(TEXT("complete"), true);
        Write();
        UE_LOG(LogTrial, Display, TEXT("TRIAL done"));
        FPlatformMisc::RequestExit(false);
    }
    void Write()
    {
        FString Text;
        FJsonSerializer::Serialize(Result, TJsonWriterFactory<>::Create(&Text));
        FFileHelper::SaveStringToFile(Text, *(Out / TEXT("raw.json")));
    }
};
IMPLEMENT_MODULE(FNiteTrialModule, NiteTrial)
