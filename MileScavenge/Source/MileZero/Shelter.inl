// World-space anchors are independent of rendering and identical on the server.
namespace Cabin
{
 enum {Front,Back,Kitchen,Bedside,Panel,Radio,Journal,Count};
 const FVector Point[]={{2300,-1259,226},{2300,-1941,226},{1971,-1858,189},{2622,-1342,193},{2398,-1290,258},{1939,-1513,239},{2009,-1382,175}};
 constexpr int Fuse=128,Power=256,Message=512,Cell=1024;
 bool InDoor(UWorld *W,int Id)
 {
  for(auto It=W->GetPlayerControllerIterator();It;++It) if(APawn *Pawn=It->IsValid()?It->Get()->GetPawn():nullptr){
   FVector D=Pawn->GetActorLocation()-Point[Id];
   if(FMath::Abs(D.Y)<45 && FMath::Abs(D.X)<(Id?108:90) && FMath::Abs(D.Z)<205)return true;
  }
  return false;
 }
}
#include "Supplies.inl"
void AHollowSky::Furnish(AActor *Owner)
{
 using namespace Cabin;
 for(int J=0;J<4;++J){
  auto *Mesh=Part<UStaticMeshComponent>(Owner,Point[J]);
  Mesh->SetStaticMesh(Asset(J==Front?TEXT("Slide0"):J==Back?TEXT("Slide1"):TEXT("Tray")));
  Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
  if(J==Bedside)Mesh->SetWorldRotation(FRotator(0,180,0));
  Mesh->RegisterComponent();Moving[J]=Mesh;
  if(J<2){auto *Block=Part<UBoxComponent>(Owner,Point[J]);Block->SetBoxExtent(FVector(J?73:55,6,119));
   Block->SetCollisionProfileName(TEXT("BlockAll"));Block->RegisterComponent();Door[J]=Block;}
 }
 for(int J:{-1,1}){
  auto *Pane=Part<UBoxComponent>(Owner,FVector(2300+J*242,-1259,271));Pane->SetBoxExtent(FVector(107,3,76));Pane->SetCollisionProfileName(TEXT("BlockAll"));Pane->RegisterComponent();}
 if(GetNetMode()==NM_DedicatedServer)return;
 Bulb=Part<UPointLightComponent>(Owner,FVector(2200,-1612,332));
 Bulb->SetAttenuationRadius(690);Bulb->SetIntensity(4800);Bulb->SetLightColor(FLinearColor(1,.53,.21));Bulb->SetCastShadows(true);Bulb->SetVisibility(false);Bulb->RegisterComponent();
 AlcoveBulb=Part<UPointLightComponent>(Owner,FVector(2530,-1450,295));
 AlcoveBulb->SetAttenuationRadius(420);AlcoveBulb->SetIntensity(1400);AlcoveBulb->SetLightColor(FLinearColor(1,.55,.24));AlcoveBulb->SetCastShadows(false);AlcoveBulb->SetVisibility(false);AlcoveBulb->RegisterComponent();
}
void AHollowSky::Animate(float DT)
{
 using namespace Cabin;
 for(int J=0;J<4;++J){
  if(!Moving[J])continue;
  bool Open=Bits&(1<<J);
  if(J<2 && !Open && Travel[J]>.76f && HasAuthority() && InDoor(GetWorld(),J)){Bits|=1<<J;Open=true;}
  Travel[J]=FMath::FInterpConstantTo(Travel[J],Open?1.f:0.f,DT,1.85f);
  float T=FMath::SmoothStep(0.f,1.f,Travel[J]);
  FVector Offset=J<2?FVector(J?-152:-116,0,0):FVector(0,J==2?36:-36,0);
  if(J<2)Offset.Y=(J? -1:1)*FMath::Min(T*130,17.f);
  Moving[J]->SetWorldLocation(Point[J]+Offset*T);
  if(J<2)Door[J]->SetCollisionEnabled(Travel[J]>.76f?ECollisionEnabled::NoCollision:ECollisionEnabled::QueryAndPhysics);
 }
 if(Bulb)Bulb->SetVisibility((Bits&Power)!=0);
 if(AlcoveBulb)AlcoveBulb->SetVisibility((Bits&Power)!=0);
}
int ARambler::Target() const
{
 using namespace Cabin;
 const FVector Pos=GetActorLocation()+FVector(0,0,bIsCrouched?29:77);
 const FVector Forward=GetControlRotation().Vector();
 int Item=FindLoot();if(Item>=0)return Item;
 double Best=1e6;int Pick=-1;
 for(int J=0;J<Count;J++){
  const FVector Delta=Point[J]-Pos;
  double D=Delta.Size(); if(D>220 || D<1)continue;
  double Dot=Forward.Dot(Delta)/D;
  if(J<2){if(FMath::Abs(Delta.Y)<35 || Dot<.61)continue;}
  else if(Dot<.91)continue;
  FHitResult Hit;
  if(J>=2 && GetWorld()->LineTraceSingleByChannel(Hit,Pos,Point[J],ECC_Visibility,FCollisionQueryParams(NAME_None,false,this)) && Hit.Distance<D-23)continue;
  double Score=D+210*(1-Dot);if(Score<Best){Best=Score;Pick=J;}
 }
 return Pick;
}
FString ARambler::Prompt(int Id) const
{
 using namespace Cabin;auto *S=GetWorld()->GetGameState<AHollowSky>();if(!S || Id<0)return {};
 if(Id>=Count)return FString(TEXT("Take   /   "))+Trail::Names[Trail::Stock[Id-Count].Kind];
 int B=S->Bits;
 if(Id<2 && (B&(1<<Id)) && InDoor(GetWorld(),Id))return TEXT("Step clear of doorway");
 if(Id<4)return FString((B&(1<<Id))?TEXT("Close  /  "):TEXT("Open  /  "))+ (Id==0?TEXT("Front door"):Id==1?TEXT("Back door"):Id==2?TEXT("Kitchen drawer"):TEXT("Bedroom drawer"));
 if(Id==Panel)return !(B&Fuse)?TEXT("Inspect fuse box"):B&Power?TEXT("Cut power"):TEXT("Restore power");
 return Id==Radio?TEXT("Tune radio  /  103.7"):TEXT("Read field journal");
}
void ARambler::Use_Implementation(int32 Id)
{
 using namespace Cabin;auto *S=GetWorld()->GetGameState<AHollowSky>();
 if(!S || Id<0 || Id>=Count+Trail::Size || Target()!=Id || GetWorld()->GetTimeSeconds()<NextUse)return;
 NextUse=GetWorld()->GetTimeSeconds()+.32f;int &B=S->Bits;
 if(Id>=Count){Collect(Id-Count);return;}
 if(Id<2 && (B&(1<<Id)) && InDoor(GetWorld(),Id))return;
 FString Text;int Sound=Id<4?1:0;
 if(Id<4)B^=1<<Id;
 if(Id==Panel){if(!(B&Fuse))Text=TEXT("Missing fuse. Check the drawer under the kitchen shelves.");else B^=Power;}
 if(Id==Journal)Text=TEXT("Oct 17    /    103.7 only answers after dark. Lock both doors first.");
 if(Id==Radio){
  if(!(B&Power))Text=TEXT("No signal. Restore power at the panel by the front door.");
  else if(S->Hour>=6 && S->Hour<18)Text=TEXT("Static. Try this frequency after dark.    [Alt+3] Night");
  else if(B&3)Text=TEXT("A whisper through the static:  'Close both doors.'");
  else {Text=TEXT("103.7    /    'You left me outside.'");Sound=2;B|=Message;}
 }
 UE_LOG(LogTemp,Display,TEXT("SHELTER used=%d bits=%d"),Id,B);Feedback(Id,Sound,Text);
}
void ARambler::Feedback_Implementation(int32 Id,int32 Sound,const FString &Line)
{
 if(GetNetMode()==NM_DedicatedServer)return;
 if(IsLocallyControlled()){Note=Line;NoteTime=4.6f;Reach=.46f;}
 if(auto *Audio=GetWorld()->GetGameState<AHollowSky>()){
  Audio->EmitAt(Cue(Sound==2?TEXT("Signal"):Sound==1?TEXT("Scrape"):TEXT("Click")),Cabin::Point[Id],.62);
  if(Id<2) Audio->EmitAt(Audio->Variation(6),Cabin::Point[Id],.42,.93);
 }
 if(Sound==2)KnockDelay=3.55f;
}
void ARambler::Presence(float DT,float Speed)
{
 NoteTime-=DT; Reach=FMath::Max(0.f,Reach-DT);
 const float Time=GetWorld()->GetTimeSeconds();
 float Walk=FMath::Min(1.f,Speed/320),Bob=FMath::Sin(Stride*PI*2)*Walk;
 float Bend=FMath::Sin(Reach*PI/.46f);
 const float Sink=Lit?0.f:6.2f;
 Grip->SetRelativeLocation(FVector(22+2*Bend,13+Walk*.88*FMath::Cos(Stride*PI),-8.3-Sink+.46*Bob+.18*FMath::Sin(Time*1.94)-Bend*4));
 Grip->SetRelativeRotation(FRotator(6+Bob-13*Bend,-10+2*Bob,-12));
 if(Lit){
  FHitResult Beam;const FVector Pos=Eyes->GetComponentLocation();
  GetWorld()->LineTraceSingleByChannel(Beam,Pos,Pos+GetControlRotation().Vector()*350,ECC_Visibility,FCollisionQueryParams(NAME_None,false,this));
  float TargetLight=Beam.bBlockingHit?FMath::Clamp(Beam.Distance*Beam.Distance*.21f,900.f,24600.f):24600.f;
  Lamp->SetIntensity(FMath::FInterpTo(Lamp->Intensity,TargetLight,DT,10.f));
 }
 Lamp->SetRelativeLocation(FVector(28,10,-6+.5*Bob));
 Lamp->SetRelativeRotation(FRotator(1.1+.49*Bob,-1.6+.24*Bob,0));
}
