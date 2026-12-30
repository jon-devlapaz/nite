#include "Hollow.h"
#include "Engine/GameViewportClient.h"
#include "GameFramework/PlayerInput.h"
#include "InputKeyEventArgs.h"
#include "Framework/Application/SlateApplication.h"
#include "Misc/ConfigCacheIni.h"
#include "UnrealClient.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Net/UnrealNetwork.h"
#include "Camera/CameraComponent.h"
#include "Components/SpotLightComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/AudioComponent.h"
#include "Components/BoxComponent.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/PlayerStart.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundWave.h"
#include "UnrealClient.h"
static UStaticMesh *Asset(FString Key)
{
    return LoadObject<UStaticMesh>(nullptr, *FString(TEXT("/Game/Mile/") + Key));
}
static USoundWave *Cue(FString Key)
{
    return LoadObject<USoundWave>(nullptr, *FString(TEXT("/Game/Mile/") + Key));
}
static const FVector Start(-5400, 49, 125);
AHollowMode::AHollowMode()
{
    GameStateClass = AHollowSky::StaticClass();
    DefaultPawnClass = ARambler::StaticClass();
    HUDClass = ARouteHUD::StaticClass();
}
void AHollowMode::InitGame(const FString &Map, const FString &Options, FString &Err)
{
    Super::InitGame(Map, Options, Err);
    bool Near=FParse::Param(FCommandLine::Get(),TEXT("shelter"));
    for (int i = 0; i < 4; i++)
        RoadStarts.Add(GetWorld()->SpawnActor<APlayerStart>(Near?FVector(2300-i*110,-970,196):Start + FVector(-i * 96, 0, 0), FRotator(0, Near?-90:13, 0)));
}
AActor *AHollowMode::ChoosePlayerStart_Implementation(AController *Player)
{
    for (int i = 0; i < RoadStarts.Num(); ++i)
    {
        AActor *Spot = RoadStarts[NextSlot++ % RoadStarts.Num()];
        if (IsValid(Spot))
            return Spot;
    }
    return Super::ChoosePlayerStart_Implementation(Player);
}
AHollowSky::AHollowSky()
{
    PrimaryActorTick.bCanEverTick = true;
}
void AHollowSky::GetLifetimeReplicatedProps(TArray<FLifetimeProperty> &OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AHollowSky, Shift);
    DOREPLIFETIME(AHollowSky, Bits);DOREPLIFETIME(AHollowSky,Taken);DOREPLIFETIME(AHollowSky,Reserve);
}
template <class T> static T *Part(AActor *A, FVector P = FVector::ZeroVector)
{
    auto *C = NewObject<T>(A);
    A->AddInstanceComponent(C);
    C->SetMobility(EComponentMobility::Movable);
    C->SetWorldLocation(P);
    return C;
}
#include "Shelter.inl"
#include "Soundscape.inl"
void AHollowSky::BeginPlay()
{
    Super::BeginPlay();
    UWorld *World = GetWorld();
    auto *A = World->SpawnActor<AActor>();
    for (FString Key :
         {TEXT("PineCamp"),TEXT("Grade"), TEXT("Asphalt"), TEXT("Line"), TEXT("Wagon"), TEXT("Lodge"), TEXT("Timber"), TEXT("Sign")})
    {
        auto *C = Part<UStaticMeshComponent>(A);
        C->SetMobility(EComponentMobility::Static);
        C->SetStaticMesh(Asset(Key));
        C->SetCollisionProfileName(TEXT("BlockAll"));
        C->RegisterComponent();
    }
    Furnish(A);Scatter(A);
    TArray<FString> Rows;
    FFileHelper::LoadFileToStringArray(Rows, *(FPaths::ProjectDir() / TEXT("SourceArt/Grove.txt")));
    TMap<FString, TArray<FTransform>> Groups;
    for (auto &Row : Rows)
    {
        TArray<FString> L;
        Row.ParseIntoArrayWS(L);
        if (L.Num() != 6)
            continue;
        auto num = [&](int I) { return FCString::Atof(*L[I]); };
        Groups.FindOrAdd(L[0]).Emplace(FRotator(0, num(4), 0), FVector(num(1), num(2), num(3)), FVector(num(5) * .01f));
    }
    for (auto &Pair : Groups)
    {
        auto *C = Part<UHierarchicalInstancedStaticMeshComponent>(A);
        C->SetStaticMesh(Asset(Pair.Key));
        C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        bool Tree = Pair.Key.StartsWith(TEXT("Crown"));
        bool Grass = Pair.Key.StartsWith(TEXT("Meadow")) || Pair.Key == TEXT("Flowers");
        C->SetCullDistances(0, Tree ? 7900 : Grass ? 1750 : 2250);
        C->SetCastShadow(Tree || Pair.Key == TEXT("Hazel"));
        C->AddInstances(Pair.Value, false, false, false);
        C->RegisterComponent();
        if (Tree)
        {
            for (auto &T : Pair.Value)
            {
                float K = T.GetScale3D().X;
                auto *B = Part<UCapsuleComponent>(A, T.GetLocation() + FVector(0, 0, 205 * K));
                B->InitCapsuleSize(27 * K, 235 * K);
                B->SetCollisionProfileName(TEXT("BlockAll"));
                B->RegisterComponent();
            }
        }
    }
    for (int S : {-1, 1})
        for (int I = 0; I < 2; I++)
        {
            auto *Wall = Part<UBoxComponent>(A, FVector(I ? 0 : S * 10050, I ? S * 10050 : 0, 0));
            Wall->SetBoxExtent(FVector(I ? 10300 : 50, I ? 50 : 10300, 4600));
            Wall->SetCollisionProfileName(TEXT("BlockAll"));
            Wall->RegisterComponent();
        }
    UE_LOG(LogTemp, Display, TEXT("MILE loaded %d instances, role %d"), Rows.Num(), int(GetNetMode()));
    if (GetNetMode() == NM_DedicatedServer)
        return;
    auto *Air = Part<USkyAtmosphereComponent>(A);
    Air->RegisterComponent();
    Sun = Part<UDirectionalLightComponent>(A);
    Sun->SetAtmosphereSunLight(true);
    Sun->SetDynamicShadowDistanceMovableLight(3450);
    Sun->SetDynamicShadowCascades(2);
    Sun->SetVolumetricScatteringIntensity(1.95);
    Sun->RegisterComponent();
    Sky = Part<USkyLightComponent>(A, FVector(0, 0, 2100));
    Sky->SetRealTimeCapture(true);
    Sky->RegisterComponent();
    Mist = Part<UExponentialHeightFogComponent>(A);
    Mist->SetFogHeightFalloff(.17);
    Mist->SetVolumetricFog(true);
    Mist->SetVolumetricFogDistance(6400);
    Mist->SetVolumetricFogScatteringDistribution(.56);
    Mist->RegisterComponent();
    for (int I : {-1, 1})
    {
        auto *L = Part<UPointLightComponent>(A, FVector(2300 + I * 89, -1200, 239));
        L->SetLightColor(FLinearColor(1, .34, .11));
        L->SetIntensity(290);
        L->SetAttenuationRadius(580);
        L->SetCastShadows(true);
        L->RegisterComponent();
    }
    SoundStart();
}
void AHollowSky::Tick(float DT)
{
    Super::Tick(DT);
    Animate(DT);
    for(int I=0;I<Loot.Num();I++){auto &D=Trail::Stock[I];Loot[I]->SetVisibility(!(Taken&(1<<I)) && (D.Drawer<0 || Travel[D.Drawer]>.95));}
    if(HasAuthority() && Reserve>0 && Hour>=6 && Hour<18){float Step=FMath::Min(DT,Reserve);Shift-=Step/25;Reserve-=Step;}
    Hour = FMath::Fmod(10.f + Shift + float(GetServerWorldTimeSeconds()) / 25.f + 48.f, 24.f);
    if (!Sun)
        return;
    Mix(DT,UGameplayStatics::GetPlayerPawn(this,0));
    if (FMath::Abs(Hour - Last) < .006)
        return;
    Last = Hour;
    float Elev = FMath::Cos((Hour - 12) * PI / 12), D = FMath::Clamp((Elev + .18f) * 3.9f, 0.f, 1.f),
          G = FMath::Clamp(Elev * 2.56f, 0.f, 1.f);
    Sun->SetWorldRotation(FRotator(-FMath::Max(1.f, Elev * 39.f), 154 + (Hour - 10) * 8, 0));
    Sun->SetLightColor(FMath::Lerp(FLinearColor(.28, .4, .8), FLinearColor(1, .28 + .57 * G, .086 + .54 * G), D));
    Sun->SetIntensity(.13 + D * (3.3 + G * 9.1));
    Sky->SetIntensity(.98 + 1.1 * D);
    Sky->SetLightColor(FLinearColor(.61 + .36 * D, .77 + .22 * D, 1));
    Mist->SetFogDensity(.060 - .016 * D);
    Mist->SetFogInscatteringColor(
        FMath::Lerp(FLinearColor(.017, .031, .064), FLinearColor(.57, .36 + .25 * G, .24 + .41 * G), D));
    Mist->SetVolumetricFogEmissive(
        FMath::Lerp(FLinearColor(.00009, .00014, .00035), FLinearColor(.00073, .00090, .00097), D));

}
ARambler::ARambler()
{
    Bag.Init(0,12);Vitals={75,72,80,100};
    PrimaryActorTick.bCanEverTick = true;
    bUseControllerRotationYaw = true;
    GetCapsuleComponent()->InitCapsuleSize(31, 88);
    auto *M = GetCharacterMovement();
    M->MaxWalkSpeed = 325;
    M->MaxStepHeight = 48;
    M->GetNavAgentPropertiesRef().bCanCrouch = true;
    M->MaxWalkSpeedCrouched = 156;
    M->JumpZVelocity = 410;
    Eyes = CreateDefaultSubobject<UCameraComponent>(TEXT("Eyes"));
    Eyes->SetupAttachment(RootComponent);
    Eyes->SetRelativeLocation(FVector(0, 0, 77));
    Eyes->bUsePawnControlRotation = true;
    Eyes->FieldOfView = 87;
    Lamp = CreateDefaultSubobject<USpotLightComponent>(TEXT("Torch"));
    Lamp->SetupAttachment(Eyes);
    Lamp->SetRelativeLocation(FVector(15, 19, -21));
    Lamp->SetInnerConeAngle(11);
    Lamp->SetOuterConeAngle(27);
    Lamp->SetIntensity(24600);
    Lamp->SetAttenuationRadius(2700);
    Lamp->SetCastShadows(true);
    Lamp->SetLightColor(FLinearColor(1, .9, .73));
    Lamp->SetVisibility(false);
}
void ARambler::BeginPlay()
{
    Super::BeginPlay();
    Proof = FParse::Param(FCommandLine::Get(), TEXT("lodgecheck")) || FParse::Param(FCommandLine::Get(), TEXT("miletest"));
    if (Proof)
        Help = false;
    auto *Body = Part<UStaticMeshComponent>(this);
    Body->SetupAttachment(GetCapsuleComponent());
    Body->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cylinder")));
    Body->SetRelativeScale3D(FVector(.48, .48, 1.68));
    Body->SetOwnerNoSee(true);
    Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Body->RegisterComponent();
    Grip=Part<UStaticMeshComponent>(this);
    Grip->SetupAttachment(Eyes);
    Grip->SetStaticMesh(Asset(TEXT("TorchGrip")));
    Grip->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Grip->SetOnlyOwnerSee(true);
    Grip->SetCastShadow(false);
    Grip->RegisterComponent();
}
void ARambler::GetLifetimeReplicatedProps(TArray<FLifetimeProperty> &OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ARambler, Lit);DOREPLIFETIME(ARambler,Bag);DOREPLIFETIME(ARambler,Vitals);
}
void ARambler::SetLamp_Implementation(bool On)
{
    Lit = On && Vitals[2]>0;
    if (On && FParse::Param(FCommandLine::Get(), TEXT("milepair")))
    {
        if (auto *Shared = GetWorld()->GetGameState<AHollowSky>())
        {
            Shared->Shift = 12;
            UE_LOG(LogTemp, Display, TEXT("MILE received torch rpc"));
        }
    }
}
void ARambler::SetHour_Implementation(int32 H)
{
    if (GetNetMode() == NM_Client || !IsLocallyControlled())
        return;
    if (auto *S = GetWorld()->GetGameState<AHollowSky>())
        S->Shift = H - 10.f - float(S->GetServerWorldTimeSeconds()) / 25.f;
}
void ARambler::ReturnToRoad_Implementation()
{
    TeleportTo(Start, FRotator(0, 13, 0));
    if (Controller)
        Controller->ClientSetRotation(FRotator(0, 13, 0));
}
void ARambler::Tick(float DT)
{
    Super::Tick(DT);
    if(HasAuthority()){
        float Rate=GetVelocity().Size2D()>350?1.7f:1.f;
        Vitals[0]=FMath::Max(0.f,Vitals[0]-DT*.23f*Rate);Vitals[1]=FMath::Max(0.f,Vitals[1]-DT*.31f*Rate);
        if(Lit){Vitals[2]=FMath::Max(0.f,Vitals[2]-DT*.62f);if(!Vitals[2])Lit=false;}
        if(!Vitals[0] || !Vitals[1])Vitals[3]=FMath::Max(0.f,Vitals[3]-DT*.65f);
    }
    Lamp->SetVisibility(Lit);
    if(KnockDelay>0 && (KnockDelay-=DT)<=0)if(auto *MixState=GetWorld()->GetGameState<AHollowSky>())MixState->EmitAt(Cue(TEXT("Knuckles")),Cabin::Point[0],.88);
    if (FParse::Param(FCommandLine::Get(), TEXT("milepair")))
    {
        if (GetNetMode() == NM_Client && IsLocallyControlled() && Stage == 0 && GetWorld()->GetTimeSeconds() > 2)
        {
            UE_LOG(LogTemp, Display, TEXT("MILE send torch"));
            SetLamp(true);
            Stage++;
        }
        auto *Shared = GetWorld()->GetGameState<AHollowSky>();
        if (Stage == 1 && Lit && Shared)
        {

            if (Shared->Shift == 12)
            {
                UE_LOG(LogTemp, Display, TEXT("MILE joined, torch confirmed and shift=12"));
                Stage = 2;
            }
        }
    }
    if (!IsLocallyControlled())
    {
        Lamp->SetWorldRotation(GetBaseAimRotation());
        return;
    }
    auto *P = Cast<APlayerController>(Controller);
    if (!P)
        return;
    auto *M = GetCharacterMovement();
    Elapsed += DT;
    auto Press = [P](FKey K) { return P->WasInputKeyJustPressed(K); };
    auto Down = [P](FKey K) { return P->IsInputKeyDown(K); };
    auto *Client = GetWorld()->GetGameViewport();
    #include "ModalCheck.inl"
    if (!Proof && Client && Client->Viewport && P->PlayerInput && FSlateApplication::IsInitialized())
    {
        const bool Active = FSlateApplication::Get().IsActive();
        const bool Focused = Active && Client->Viewport->HasFocus();
        const bool Captured = Focused && Client->Viewport->HasMouseCapture();
        if (!MouseReady)
        {
            GConfig->GetFloat(TEXT("Nite.Mouse"), TEXT("Sensitivity"), LookSpeed, GGameUserSettingsIni);
            LookSpeed = FMath::Clamp(LookSpeed, .1f, 5.f);
        }
        const bool Modal = Pack || Paused;
        if (Modal != WasModal)
        {
            if (Modal)
            {
                P->SetShowMouseCursor(true);
                FInputModeGameAndUI Mode;
                Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
                Mode.SetHideCursorDuringCapture(false);
                P->SetInputMode(Mode);
                WasCaptured = false;
            }
            else if (Active && Focused)
            {
                P->SetShowMouseCursor(false);
                P->SetInputMode(FInputModeGameOnly().SetConsumeCaptureMouseDown(false));
                WasCaptured = false;
            }
            MouseReady = true;
            WasModal = Modal;
        }
        else if (!Modal && Active && (!MouseReady || (Focused && !WasFocused) || Press(EKeys::LeftMouseButton)))
        {
            P->SetShowMouseCursor(false);
            P->SetInputMode(FInputModeGameOnly().SetConsumeCaptureMouseDown(false));
            MouseReady = true;
        }
        SpeedToast = FMath::Max(0.f, SpeedToast - DT);
        int Step = int(Press(EKeys::Equals) || Press(EKeys::Add)) - int(Press(EKeys::Hyphen) || Press(EKeys::Subtract));
        if (Step && Focused)
        {
            LookSpeed = FMath::Clamp(LookSpeed + .1f * Step, .1f, 5.f);
            GConfig->SetFloat(TEXT("Nite.Mouse"), TEXT("Sensitivity"), LookSpeed, GGameUserSettingsIni);
            GConfig->Flush(false, GGameUserSettingsIni);
            SpeedToast = 2.f;
        }
        const bool EffectiveCaptured = !Modal && Captured;
        if (EffectiveCaptured != WasCaptured || Step)
            UE_LOG(LogTemp, Display, TEXT("MILE mouse captured=%d speed=%.1f"), int(EffectiveCaptured), LookSpeed);
        // Drop the first delta after capture so switching apps or closing a menu can't spin the camera.
        if (!Modal && Captured && WasCaptured)
        {
            const double Scale = .075 * LookSpeed;
            auto Rot = P->GetControlRotation();
            Rot.Yaw += P->PlayerInput->GetRawKeyValue(EKeys::MouseX) * Scale;
            Rot.Pitch = FMath::Clamp(FRotator::NormalizeAxis(Rot.Pitch) - P->PlayerInput->GetRawKeyValue(EKeys::MouseY) * Scale, -86., 86.);
            P->SetControlRotation(Rot);
        }
        WasFocused = Focused;
        WasCaptured = EffectiveCaptured;
    }
    Pulse-=DT;Alert-=DT;
    if(auto *SkyState=GetWorld()->GetGameState<AHollowSky>()){
        float Left=Trail::Left(SkyState->Hour);if(Left>0)Left+=SkyState->Reserve;
        if((PrevLeft>60 && Left<=60)||(PrevLeft>30 && Left<=30)||(PrevLeft>0 && Left==0)){Alert=4;UGameplayStatics::PlaySound2D(this,Cue(TEXT("Alarm")),.35);}
        PrevLeft=Left;
    }
    if(Paused){
        Watch=false;
        if(Press(EKeys::Escape)){Paused=false;return;}
        if(Press(EKeys::Q)){UKismetSystemLibrary::QuitGame(this,P,EQuitPreference::Quit,false);return;}
        if(Press(EKeys::LeftMouseButton)){
            int32 VX=0,VY=0;float MX=0,MY=0;
            P->GetViewportSize(VX,VY);
            if(VX>0 && VY>0 && P->GetMousePosition(MX,MY)){
                float U=FMath::Clamp(float(VX)/1536.f,.78f,1.75f);
                float SX=MX/U,SY=MY/U,X=float(VX)/U/2-240,Y=float(VY)/U/2-155;
                if(SX>=X+36 && SX<=X+444){
                    if(SY>=Y+96 && SY<=Y+146){Paused=false;return;}
                    if(SY>=Y+160 && SY<=Y+210){UKismetSystemLibrary::QuitGame(this,P,EQuitPreference::Quit,false);return;}
                }
            }
        }
        return;
    }
    if(Press(EKeys::Tab)||Press(EKeys::I)||(Pack && Press(EKeys::Escape))){Pack=!Pack;Watch=false;if(Pack && Note==TEXT("Pack full   /   Tab to use supplies"))NoteTime=0;UGameplayStatics::PlaySound2D(this,Cue(Pack?TEXT("Zip0"):TEXT("Zip1")),.21);return;}
    if(Pack && !FParse::Param(FCommandLine::Get(),TEXT("trailcheck"))){
        Watch=false;
        NoteTime=FMath::Max(0.f,NoteTime-DT);
        if(Press(EKeys::One))Consume(0);
        if(Press(EKeys::Two))Consume(1);
        if(Press(EKeys::Three))Consume(2);
        if(Press(EKeys::Four))Consume(3);
        const bool LMB=Press(EKeys::LeftMouseButton),RMB=Press(EKeys::RightMouseButton),DropKey=Press(EKeys::X);
        if(LMB||RMB||DropKey){
            int32 VX=0,VY=0;float MX=0,MY=0;
            P->GetViewportSize(VX,VY);
            if(VX>0 && VY>0 && P->GetMousePosition(MX,MY)){
                float U=FMath::Clamp(float(VX)/1536.f,.78f,1.75f);
                float SX=MX/U,SY=MY/U,X=float(VX)/U/2-376,Y=float(VY)/U/2-227;
                for(int J=0;J<9;J++){
                    float A=X+26+(J%4)*177,Z=Y+68+(J/4)*61;
                    if(SX>=A && SX<=A+169 && SY>=Z && SY<=Z+54){
                        if(LMB && J<4)Consume(J);
                        else if(RMB||DropKey)Drop(J);
                        break;
                    }
                }
            }
        }
        return;
    }
    if(Press(EKeys::Escape)){Paused=true;Watch=false;return;}
    Watch=Down(EKeys::T);
    const bool Alt=Down(EKeys::LeftAlt)||Down(EKeys::RightAlt);
    if(Press(EKeys::M)){
        if(auto *Audio=GetWorld()->GetGameState<AHollowSky>()){
            Audio->MuteBirds=!Audio->MuteBirds;
            if(Audio->MuteBirds && IsValid(Audio->Birds))Audio->Birds->Stop();
            Audio->NextCall=.35f;
            GConfig->SetBool(TEXT("Nite.Audio"),TEXT("MuteBirds"),Audio->MuteBirds,GGameUserSettingsIni);
            GConfig->Flush(false,GGameUserSettingsIni);
            Note=Audio->MuteBirds?TEXT("Bird calls   /   Off"):TEXT("Bird calls   /   On");NoteTime=2;
        }
    }
    if (Press(EKeys::H))
    {
        Help = Elapsed > 22 || !Help;
        Elapsed = 0;
    }
    if (Press(EKeys::F))
    {
        SetLamp(!Lit);
        UGameplayStatics::PlaySound2D(this, Cue(TEXT("Click")), .4);
    }
    if (Alt && Press(EKeys::One))
        SetHour(10);
    if (Alt && Press(EKeys::Two))
        SetHour(17);
    if (Alt && Press(EKeys::Three))
        SetHour(22);
    if (Alt && Press(EKeys::Four))
        SetHour(6);
    if ((Alt && Press(EKeys::R)) || GetActorLocation().Z < -1250)
        ReturnToRoad();
    if (Down(EKeys::LeftControl) || Down(EKeys::C))
        Crouch();
    else
        UnCrouch();
    if (Press(EKeys::SpaceBar))
        Jump();
    if (!Down(EKeys::SpaceBar))
        StopJumping();
    const float Speed = GetVelocity().Size2D();
    Presence(DT,Speed);
    #include "TrailCheck.inl"
    if(Press(EKeys::E)){int Id=Target();if(Id>=0)Use(Id);}
    if(Alt && Press(EKeys::B) && HasAuthority()){
        if(TeleportTo(FVector(2300,-970,196),FRotator(0,-90,0)))P->SetControlRotation(FRotator(0,-90,0));
    }
    bool Run = Down(EKeys::LeftShift) && Vitals[3]>0 && Energy > .03 && !bIsCrouched;
    Energy = FMath::Clamp(Energy + DT * (Run && Speed > 350 ? -.094f : .073f), 0.f, 1.f);
    M->MaxWalkSpeed = Run ? 565 : 325;
    AddMovementInput(GetActorForwardVector(), int(Down(EKeys::W)) - int(Down(EKeys::S)));
    AddMovementInput(GetActorRightVector(), int(Down(EKeys::D)) - int(Down(EKeys::A)));
    if (M->IsMovingOnGround())
    {
        float Before = Stride;
        Stride += DT * Speed / 185;
        if (int(Before) != int(Stride))
            if(auto *WorldAudio=GetWorld()->GetGameState<AHollowSky>())WorldAudio->WalkSound(this,Speed);
    }
    Eyes->SetRelativeLocation(
        FVector(0, 0, (bIsCrouched ? 29 : 77) + 1.6 * FMath::Sin(Stride * 2 * PI) * FMath::Min(1.f, Speed / 325)));
    #include "Listen.inl"
    #include "Check.inl"
    if (Proof)
    {
        auto Log = [&]() {
            UE_LOG(LogTemp, Display, TEXT("MILE stage %d t=%.1f %s floor=%d lamp=%d"), Stage, Elapsed,
                   *GetActorLocation().ToString(), int(M->IsMovingOnGround()), int(Lit));
        };
        auto Shot = [&](FString N) {
            Log();
            FScreenshotRequest::RequestScreenshot(
                FPaths::ConvertRelativePathToFull(FPaths::ProjectDir() / TEXT("Shots") / N + TEXT(".png")), false,
                false);
            Stage++;
        };
        auto Go = [&](double x, double y, double z, double yaw) {
            SetActorLocation(FVector(x, y, z), false, nullptr, ETeleportType::TeleportPhysics);
            M->StopMovementImmediately();
            P->SetControlRotation(FRotator(-4, yaw, 0));
        };
        if (Stage == 0 && Elapsed > 7)
            Shot(TEXT("road"));
        if (Stage == 1 && Elapsed > 8)
        {
            Go(-4930, -39, 145, 17);
            Stage++;
        }
        if (Stage == 2 && Elapsed > 10)
            Shot(TEXT("sign"));
        if (Stage == 3 && Elapsed > 11)
        {
            Go(-3110, 1830, 420, 132);
            Stage++;
        }
        if (Stage == 4 && Elapsed > 14)
            Shot(TEXT("woods"));
        if (Stage == 5 && Elapsed > 15)
        {
            Go(2190, -273, 320, -81);
            SetHour(17);
            Stage++;
        }
        if (Stage == 6 && Elapsed > 18)
            Shot(TEXT("evening"));
        if (Stage == 7 && Elapsed > 19)
        {
            Go(-4100, 182, 153, -11);
            SetHour(22);
            SetLamp(true);
            Stage++;
        }
        if (Stage == 8 && Elapsed > 22)
            Shot(TEXT("night"));
        if (Stage == 9 && Elapsed > 23)
        {
            Go(-5400, 39, 138, 15);
            SetHour(10);
            SetLamp(false);
            Stage++;
        }
        if (Stage == 10 && Elapsed > 25)
        {
            M->MaxWalkSpeed = 540;
            AddMovementInput(GetActorForwardVector(), 1);
            Times.Add(DT);
            if (Elapsed > 32)
            {
                Log();
                Times.Sort();
                double Sum = 0;
                for (float T : Times)
                    Sum += T;
                UE_LOG(LogTemp, Display, TEXT("MILE benchmark %d frames %.1f fps p95 %.2f ms"), Times.Num(),
                       Times.Num() / Sum, 1000 * Times[Times.Num() * 95 / 100]);
                Stage++;
            }
        }
        if (Stage == 11 && Elapsed > 33)
            UKismetSystemLibrary::QuitGame(this, P, EQuitPreference::Quit, false);
    }
}
void ARouteHUD::DrawHUD()
{
    Super::DrawHUD();
    auto *P = Cast<ARambler>(GetOwningPawn());
    auto *S = GetWorld()->GetGameState<AHollowSky>();
    if (!Canvas || !P || !S || P->Proof)
        return;
    float W = Canvas->SizeX, H = Canvas->SizeY, U = FMath::Clamp(W / 1536, .78f, 1.75f);
    auto Text = [&](const FString &T, float x, float y, float Scale, FLinearColor C) {
        DrawText(T, C, x * U, y * U, GEngine->GetMediumFont(), U * Scale);
    };
    FLinearColor Ink(.93, .87, .72), Gold(.92, .58, .22);
    DrawRect(FLinearColor(0, 0, 0, .55), 27 * U, 25 * U, 245 * U, 55 * U);
    Text(TEXT("N I T E    /    M I L E    0     +     04.3A"), 41, 33, .87, Gold);
    Text(FString::Printf(TEXT("Hollow Creek       %02d:%02d"), int(S->Hour), int(S->Hour * 60) % 60), 41, 50, 1.1, Ink);
    #include "Pack.inl"
    if (!P->Pack && !P->Paused)
        DrawRect(Ink, W * .5 - 1, H * .5 - 1, 2, 2);
    if ((!P->Pack && !P->Paused && !P->WasCaptured) || P->SpeedToast > 0.f)
    {
        DrawRect(FLinearColor(0, 0, 0, .65), 27 * U, 86 * U, 245 * U, 32 * U);
        Text(!P->WasCaptured ? FString(TEXT("Click to capture mouse")) : FString::Printf(TEXT("Mouse speed   %.0f%%"), P->LookSpeed * 100), 41, 93, 1.f, Gold);
    }
    if (P->Pack || P->Paused)
        return;
    const int Id=P->Target();
    auto Caption=[&](FString Line,float Y,FLinearColor Tint){
        float TW,TH;GetTextSize(Line,TW,TH,GEngine->GetMediumFont(),U*1.07);
        DrawRect(FLinearColor(.008,.012,.01,.82),(W-TW)/2-14*U,Y-7*U,TW+28*U,TH+14*U);
        DrawText(Line,Tint,(W-TW)/2,Y,GEngine->GetMediumFont(),U*1.07);
    };
    if(Id>=0)Caption(FString(TEXT("E    /    "))+P->Prompt(Id),H*.59,Ink);
    if(P->NoteTime>0 && !P->Note.IsEmpty())Caption(P->Note,H*.78,Gold);
    else if(FVector::Dist(P->GetActorLocation(),Cabin::Point[0])<980 && !(S->Bits&Cabin::Message)){
        FString Hint=!(S->Bits&Cabin::Fuse)?TEXT("Find the fuse in the kitchen drawer"):!(S->Bits&Cabin::Power)?TEXT("Restore power at the front door panel"):TEXT("Close both doors and tune the radio after dark   [Alt+3]");
        Text(Hint,40,125,.99,Gold);
    }
    if (P->Energy < .99)
        DrawRect(Gold, 36 * U, H - 88 * U, 188 * P->Energy * U, 3 * U);
    if (P->Help && P->Elapsed < 22)
    {
        DrawRect(FLinearColor(0, 0, 0, .61), 27 * U, H - 72 * U, 780 * U, 52 * U);
        Text(TEXT("E  Use     F  Beam     WASD  Walk     Shift  Run     Alt+B  Cabin     Alt+R  Road     Esc  Pause"),
             40, H / U - 65, .98, Ink);
        Text(TEXT("Tab / I  Backpack     T  Watch     M  Birds     Alt+1-4  Time     - / +  Mouse speed     H  Controls"), 40, H / U - 45,
             .92, Gold);
    }
}
