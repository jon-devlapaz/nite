#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/Character.h"
#include "GameFramework/HUD.h"
#include "Hollow.generated.h"

UCLASS()
class AHollowMode : public AGameModeBase
{
    GENERATED_BODY()
  public:
    AHollowMode();
    virtual AActor *ChoosePlayerStart_Implementation(AController *Player) override;
    UPROPERTY() TArray<TObjectPtr<AActor>> RoadStarts;
    int32 NextSlot = 0;
    virtual void InitGame(const FString &, const FString &, FString &) override;
};
UCLASS()
class AHollowSky : public AGameStateBase
{
    GENERATED_BODY()
  public:
    AHollowSky();
    void BeginPlay() override;
    void Tick(float) override;
    void GetLifetimeReplicatedProps(TArray<FLifetimeProperty> &) const override;
    UPROPERTY(Replicated) float Shift = 0;
    UPROPERTY(Replicated) int32 Taken=0;
    UPROPERTY(Replicated) float Reserve=0;
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> Loot;
    void Scatter(AActor* Owner);
    float Hour = 10;
    UDirectionalLightComponent *Sun = nullptr;
    USkyLightComponent *Sky = nullptr;
    class UExponentialHeightFogComponent *Mist = nullptr;
    UPROPERTY() TMap<FString,TObjectPtr<class USoundWave>> Sounds;
    UPROPERTY() TObjectPtr<class USoundAttenuation> Range;
    int Previous[7]={};
    bool MuteBirds=false;
    float NextCall=5;
    TArray<int32> Calls;
    float MixTime=0,ShelterMix=0,EventIn=14,Hush=0;
    bool WasInside=false;
    FVector EventPoint=FVector::ZeroVector;
    USoundWave *Variation(int Group);
    void SoundStart();
    void WalkSound(class ARambler *Walker,float Speed);
    void Mix(float DT,APawn *Listener);
    void EmitAt(class USoundBase *Wave,FVector At,float Gain,float Pitch=1);
    UAudioComponent *Breeze=nullptr,*Room=nullptr;
    UAudioComponent *Birds = nullptr, *Crickets = nullptr, *Stream = nullptr;
    UPROPERTY(Replicated) int32 Bits=0;
    void Furnish(AActor *Owner);
    void Animate(float DT);
    UStaticMeshComponent *Moving[4]={};
    class UBoxComponent *Door[2]={};
    class UPointLightComponent *Bulb=nullptr,*AlcoveBulb=nullptr;
    float Travel[4]={};
    float Last = -20;
};
UCLASS()
class ARambler : public ACharacter
{
    GENERATED_BODY()
  public:
    ARambler();
    void BeginPlay() override;
    void Tick(float) override;
    void GetLifetimeReplicatedProps(TArray<FLifetimeProperty> &) const override;
    UFUNCTION(Server, Reliable) void SetLamp(bool On);
    UFUNCTION(Server, Reliable) void SetHour(int32 H);
    UFUNCTION(Server, Reliable) void ReturnToRoad();
    UPROPERTY(Replicated) bool Lit = false;
    UPROPERTY() class UCameraComponent *Eyes;
    UPROPERTY() class USpotLightComponent *Lamp;
    UFUNCTION(Server, Reliable) void Use(int32 Id);
    UFUNCTION(NetMulticast, Reliable) void Feedback(int32 Id,int32 Sound,const FString &Line);
    UPROPERTY() class UStaticMeshComponent *Grip;
    UPROPERTY(Replicated) TArray<int32> Bag;
    UPROPERTY(Replicated) TArray<float> Vitals;
    UFUNCTION(Client,Reliable) void Notify(const FString &Line,bool Flash);
    UFUNCTION(Server,Reliable) void Consume(int32 K);
    UFUNCTION(Server,Reliable) void Drop(int32 K);
    int FindLoot() const;
    void Collect(int Index);
    float Pulse=0,PrevLeft=-1,Alert=0;
    bool Pack=false,Paused=false,Watch=false,WasModal=false;
    int Target() const;
    FString Prompt(int Id) const;
    void Presence(float DT,float Speed);
    FString Note;
    float NextUse=0, NoteTime=0, KnockDelay=0, Reach=0;
    float Energy = 1, Elapsed = 0, Stride = 0;
    bool Help = true, Proof = false;
    float LookSpeed = 1.f, SpeedToast = 0.f;
    bool MouseReady = false, WasFocused = false, WasCaptured = false;
    TArray<float> Times;
    int32 Stage = 0, LastMove = -1;
};
UCLASS()
class ARouteHUD : public AHUD
{
    GENERATED_BODY()
  public:
    void DrawHUD() override;
};
