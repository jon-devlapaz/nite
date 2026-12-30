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
    float Hour = 10;
    UDirectionalLightComponent *Sun = nullptr;
    USkyLightComponent *Sky = nullptr;
    class UExponentialHeightFogComponent *Mist = nullptr;
    UAudioComponent *Birds = nullptr, *Crickets = nullptr, *Stream = nullptr;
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
    float Energy = 1, Elapsed = 0, Stride = 0;
    bool Help = true, Proof = false;
    float LookSpeed = 1.f, SpeedToast = 0.f;
    bool MouseReady = false, WasFocused = false, WasCaptured = false;
    TArray<float> Times;
    int32 Stage = 0;
};
UCLASS()
class ARouteHUD : public AHUD
{
    GENERATED_BODY()
  public:
    void DrawHUD() override;
};
