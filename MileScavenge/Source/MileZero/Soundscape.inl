// Local presentation only. Spatial events use world positions, never camera-relative pan.
#include "Sound/SoundAttenuation.h"
#include "AudioMixerBlueprintLibrary.h"
namespace Woods {
static bool Testing(){static bool B=FParse::Param(FCommandLine::Get(),TEXT("soundcheck"));return B;}
static int Surface(FVector P){
    if(FMath::Abs(P.X-2300)<450 && P.Y>-1950 && P.Y<-1124)return 1;
    // Blender Y is inverted on export. Match the road spline and gravel shoulder.
    double Edge=FMath::Abs(P.Y+500*FMath::Sin(P.X/1700)+140*FMath::Sin(P.X/900));
    return Edge<340?2:Edge<475?3:0;
}
static const TCHAR* Sets[]={TEXT("Fgrass"),TEXT("Fwood"),TEXT("Fboots"),TEXT("Fgravel"),TEXT("Fabric"),TEXT("Branch"),TEXT("Fdoor")};
static const int Sizes[]={9,9,9,10,5,5,9};
}
USoundWave* AHollowSky::Variation(int Group){
    int &Prev=Previous[Group];
    Prev=(Prev+FMath::RandRange(1,Woods::Sizes[Group]-1))%Woods::Sizes[Group];
    return Sounds.FindRef(FString(Woods::Sets[Group])+FString::FromInt(Prev));
}
void AHollowSky::SoundStart(){
    if(GetNetMode()==NM_DedicatedServer || FParse::Param(FCommandLine::Get(),TEXT("nosound")))return;
    for(int G=0;G<7;++G)for(int N=0;N<Woods::Sizes[G];N++){
        FString Key=FString(Woods::Sets[G])+FString::FromInt(N);
        Sounds.Add(Key,Cue(Key));
    }
    Range=NewObject<USoundAttenuation>(this);
    auto &A=Range->Attenuation;
    A.bSpatialize=true;A.bAttenuate=true;A.AttenuationShapeExtents=FVector(195,0,0);A.FalloffDistance=1340;
    GConfig->GetBool(TEXT("Nite.Audio"),TEXT("MuteBirds"),MuteBirds,GGameUserSettingsIni);
    for(int I=0;I<9;I++){
        FString Key=FString::Printf(TEXT("WildBird%d"),I);
        Sounds.Add(Key,Cue(Key));
    }
    Birds=NewObject<UAudioComponent>(this);
    AddInstanceComponent(Birds);
    Birds->bAutoActivate=false;
    Birds->SetAttenuationSettings(Range);
    Birds->RegisterComponent();
    Crickets=UGameplayStatics::SpawnSound2D(this,Cue(TEXT("Night")),.01f);
    Breeze=UGameplayStatics::SpawnSound2D(this,Cue(TEXT("Canopy")),.22f);
    Room=UGameplayStatics::SpawnSound2D(this,Cue(TEXT("RoomTone")),.01f);
    Stream=UGameplayStatics::SpawnSound2D(this,Cue(TEXT("Brook")),.003f);
    for(auto *C:{Birds,Crickets,Breeze,Stream})if(IsValid(C))C->SetLowPassFilterEnabled(true);
    UE_LOG(LogTemp,Display,TEXT("GROVE loaded %d variations; loops %d%d%d%d%d"),Sounds.Num(),IsValid(Birds),IsValid(Crickets),IsValid(Breeze),IsValid(Room),IsValid(Stream));
}
void AHollowSky::EmitAt(USoundBase *Wave,FVector At,float Gain,float Pitch){
    if(!Range || !Wave)return;
    UGameplayStatics::PlaySoundAtLocation(this,Wave,At,Gain,Pitch,0,Range);
    if(Woods::Testing())UE_LOG(LogTemp,Display,TEXT("GROVE spatial %s %s"),*Wave->GetName(),*At.ToString());
}
void AHollowSky::WalkSound(ARambler *Walker,float Speed){
    if(!Range)return;
    int Surface=Woods::Surface(Walker->GetActorLocation());
    float Force=Walker->bIsCrouched?.20f:Speed>360?.78f:.54f;
    USoundWave *Foot=Variation(Surface);
    UGameplayStatics::PlaySound2D(this,Foot,Force,FMath::FRandRange(.95,1.045));
    UGameplayStatics::PlaySound2D(this,Variation(4),Force*(.115f+.008f*Trail::Load(Walker->Bag)),FMath::FRandRange(.85,1.15));
    if(Woods::Testing() && Foot)UE_LOG(LogTemp,Display,TEXT("GROVE step %s"),*Foot->GetName());
}
void AHollowSky::Mix(float DT,APawn *Listener){
    if(!Range || !Listener)return;
    FVector P=Listener->GetActorLocation();
    bool Inside=FMath::Abs(P.X-2300)<438 && FMath::Abs(P.Y+1600)<341 && P.Z>100 && P.Z<380;
    float Seal=Inside?1-.52f*FMath::Max(Travel[0],Travel[1]):0;
    ShelterMix=FMath::FInterpTo(ShelterMix,Seal,DT,4.f);
    const float Day=FMath::SmoothStep(5.6f,6.6f,Hour)*(1-FMath::SmoothStep(17.f,18.35f,Hour));
    const bool Dark=Hour>=17 || Hour<6;
    // Three phases: wildlife withdraws, one off-axis sound, slow recovery.
    EventIn-=DT;
    if(EventIn<=0){
        if(Dark){
            Hush=7.5f;EventIn=FMath::FRandRange(39.f,78.f);
            FVector Side=Listener->GetControlRotation().Vector().GetSafeNormal2D().RotateAngleAxis(FMath::RandBool()?115:-115,FVector::UpVector);
            EventPoint=Inside?FVector(FMath::RandBool()?2540:2060,-1960,249):P+Side*FMath::FRandRange(540.f,870.f);
            WasInside=Inside;
        }else EventIn=FMath::FRandRange(8.f,19.f);
    }
    float Before=Hush;Hush=FMath::Max(0.f,Hush-DT);
    if(Before>4.2f && Hush<=4.2f){
        if(WasInside)EmitAt(Cue(TEXT("Knuckles")),EventPoint,.82,.89);
        else EmitAt(Variation(5),EventPoint,.88,.85);
    }
    NextCall-=DT;
    if(!MuteBirds && NextCall<=0 && Day>.35f && Hush<=0 && !Birds->IsPlaying()){
        // Without replacement; skip the most recent call across bag boundaries.
        if(Calls.IsEmpty())for(int I=0;I<9;I++)Calls.Add(I);
        int Pick=FMath::RandHelper(Calls.Num());
        auto CallAt=[&](int I){return Sounds.FindRef(FString::Printf(TEXT("WildBird%d"),Calls[I])).Get();};
        if(Calls.Num()>1 && Birds->GetSound()==CallAt(Pick))Pick=(Pick+1)%Calls.Num();
        auto *Clip=CallAt(Pick);Calls.RemoveAtSwap(Pick);
        if(Clip){
            FVector Offset=FVector(FMath::FRandRange(590.f,990.f),0,390).RotateAngleAxis(FMath::FRandRange(0.f,360.f),FVector::UpVector);
            Birds->SetWorldLocation(P+Offset);Birds->SetSound(Clip);Birds->Play();
            if(Woods::Testing())UE_LOG(LogTemp,Display,TEXT("GROVE bird %s"),*Clip->GetName());
        }
        NextCall=FMath::FRandRange(12.f,29.f);
    }
    MixTime-=DT;if(MixTime>0)return;MixTime=.033f;
    float Life=1-.94f*FMath::SmoothStep(0.f,2.5f,Hush)*(1-FMath::SmoothStep(5.3f,7.5f,Hush));
    float Creek=FMath::Clamp(1.-FMath::Abs(P.Y-3400+300*FMath::Sin(P.X*.00134))/1400,0.,1.);
    auto Layer=[&](UAudioComponent *C,float V){if(IsValid(C)){
        C->SetVolumeMultiplier(.002f+V*(1-.77f*ShelterMix));
        C->SetLowPassFilterFrequency(FMath::Lerp(19000.f,1150.f,FMath::Sqrt(ShelterMix)));
    }};
    Layer(Birds,MuteBirds?0.f:.36f*Day*Life);
    Layer(Crickets,.38f*(1-Day)*Life);
    Layer(Stream,.09f*Creek);Layer(Breeze,.22f+.08f*Life);
    if(IsValid(Room))Room->SetVolumeMultiplier(.002f+((Bits&Cabin::Power)?.15f:.04f)*ShelterMix);
}
