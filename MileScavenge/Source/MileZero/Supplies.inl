namespace Trail {
struct Drop {int Kind;FVector At;int Drawer=-1;};
const Drop Stock[]={
 {10,{1971,-1835,180},2},{11,{2622,-1365,184},3},
 {0,{1920,-1870,210}},{1,{2040,-1873,210}},{2,{2595,-1363,184},3},
 {4,{-3180,1895,103}},{0,{-3130,1910,103}},{1,{-3102,1883,103}},
 {9,{-3073,1905,103}},{6,{-3020,1896,103}},{5,{-3098,1925,103}},
 {2,{-3350,2135,167}},{7,{-3310,2120,167}},{3,{-3260,2140,167}},
 {9,{-3210,2125,167}},{8,{-3380,2115,167}},{0,{-3240,2114,167}}, {1,{-3328,2156,167}}};
const TCHAR* Names[]={TEXT("Beans"),TEXT("Water"),TEXT("Battery"),TEXT("Medicine"),TEXT("Lumber"),TEXT("Nails"),TEXT("Cord"),TEXT("Tape"),TEXT("Amber"),TEXT("Light bulb"),TEXT("Fuse"),TEXT("Note")};
constexpr int Size=UE_ARRAY_COUNT(Stock),Limit=10;
int Load(const TArray<int32>& Bag){int N=0;for(int I=0;I<9;I++)N+=Bag[I];return N;}
float Left(float H){return H>=6 && H<18?(18-H)*25:0;}
}
void AHollowSky::Scatter(AActor* Owner){
 for(auto &D:Trail::Stock){auto *C=Part<UStaticMeshComponent>(Owner,D.At);C->SetStaticMesh(Asset(FString::Printf(TEXT("Supply%d"),D.Kind)));C->SetCollisionEnabled(ECollisionEnabled::NoCollision);C->RegisterComponent();Loot.Add(C);}
}
int ARambler::FindLoot()const{
 auto *S=GetWorld()->GetGameState<AHollowSky>();if(!S)return -1;
 FVector Eye=GetActorLocation()+FVector(0,0,bIsCrouched?29:77),Aim=GetControlRotation().Vector().GetSafeNormal();
 double BestDirect=1e9,BestCone=1e9;int DirectPick=-1,ConePick=-1;
 for(int J=0;J<Trail::Size;J++){
  auto &D=Trail::Stock[J];if(S->Taken&(1<<J) || (D.Drawer>=0 && S->Travel[D.Drawer]<.96))continue;
  FVector End=D.At+FVector(0,0,D.Kind==11?1:(D.Kind==1?10:6)),V=End-Eye;double Dist=V.Size();if(Dist>215 || Dist<1)continue;
  double Along=V.Dot(Aim);if(Along<=0)continue;
  double Dot=Along/Dist;if(Dot<.986)continue;
  FHitResult Hit;if(GetWorld()->LineTraceSingleByChannel(Hit,Eye,End,ECC_Visibility,FCollisionQueryParams(NAME_None,false,this)) && Hit.Distance<Dist-10)continue;
  double LineDist=FVector::CrossProduct(Aim,V).Size();
  double HitRadius=D.Kind==1?9.5:(D.Kind==4?12.0:7.5);
  if(LineDist<=HitRadius && Along<BestDirect){BestDirect=Along;DirectPick=J+Cabin::Count;}
  double Score=LineDist*10.0+Along*.25;
  if(Score<BestCone){BestCone=Score;ConePick=J+Cabin::Count;}
 }return DirectPick>=0?DirectPick:ConePick;
}
void ARambler::Collect(int Index){
 auto *S=GetWorld()->GetGameState<AHollowSky>();int K=Trail::Stock[Index].Kind;
 if(K<9 && Trail::Load(Bag)>=Trail::Limit){Notify(TEXT("Pack full   /   Tab to use supplies"),false);return;}
 S->Taken|=1<<Index; Bag[K]++;
 FString Line=FString(TEXT("+1    /    "))+Trail::Names[K];
 if(K==10){S->Bits|=Cabin::Fuse;Line=TEXT("Fuse secured. Check the panel by the front door.");}
 if(K==11){S->Bits|=Cabin::Cell;Line=TEXT("They always knock three times.");}
 if(K==9){float Back=FMath::Min(1.2f,Trail::Left(S->Hour)>0?S->Hour-6:0.f);S->Shift-=Back;S->Hour-=Back;S->Reserve+=30-Back*25;Line=Back>0?TEXT("+30 SECONDS    /    DAYLIGHT"):TEXT("+30 SECONDS    /    BANKED FOR DAWN");}
 UE_LOG(LogTemp,Display,TEXT("PICK %d %s hour %.3f"),Index,*Line,S->Hour);Notify(Line,K==9);
}
void ARambler::Notify_Implementation(const FString &Line,bool Flash){Note=Line;NoteTime=3;Reach=.46;Pulse=Flash?2:0;UGameplayStatics::PlaySound2D(this,Cue(Flash?TEXT("Filament"):TEXT("Pack")),.55);}
void ARambler::Consume_Implementation(int32 K){
 if(K<0 || K>=4 || !Bag[K])return;
 float &V=Vitals[K];if(V>=85){Notify(TEXT("Above 85%   /   Save it"),false);return;}
 Bag[K]--;V=FMath::Min(100.f,V+55);Notify(FString(TEXT("Used    /    "))+Trail::Names[K],false);
}
void ARambler::Drop_Implementation(int32 K){
 if(K<0 || K>=9 || !Bag[K])return;
 Bag[K]--;Notify(FString(TEXT("Discarded    /    "))+Trail::Names[K],false);
}
