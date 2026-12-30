if(FParse::Param(FCommandLine::Get(),TEXT("lodgecheck"))){
 auto *S=GetWorld()->GetGameState<AHollowSky>();
 auto Go=[&](double X1,double Y1,int Id){SetActorLocation(FVector(X1,Y1,200),false,nullptr,ETeleportType::TeleportPhysics);M->StopMovementImmediately();P->SetControlRotation((Cabin::Point[Id]-FVector(X1,Y1,272)).Rotation());};
 auto Try=[&](int Id){UE_LOG(LogTemp,Display,TEXT("VISIT want=%d target=%d pos=%s grounded=%d"),Id,Target(),*GetActorLocation().ToString(),int(M->IsMovingOnGround()));if(Id==Target())Use(Id);};
 auto Capture=[&](FString N){FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("Shots")/N+TEXT(".png")),false,false);};
 if(Elapsed>4 && Stage<3 && GetActorLocation().Y>-1140)AddMovementInput(FVector(0,-1,0),1);
 if(Stage==3 && GetActorLocation().Y>-1430)AddMovementInput(FVector(0,-1,0),1);
 if(Stage==19 && GetActorLocation().Y>-2090)AddMovementInput(FVector(0,-1,0),1);
 if(Elapsed<4+Stage*1.04){
  if(Elapsed>4+Stage*1.04-.54 && Stage!=LastMove){
   LastMove=Stage;
   if(Stage==5)Go(2300,-1400,0);
   if(Stage==8)Go(2420,-1420,4);
   if(Stage==12)Go(2080,-1500,5);
   if(Stage==14){Go(2290,-1390,1);P->SetControlRotation(FRotator(-6,-126,0));}
  }
  return;
 }
 switch(Stage++){
 case 0:SetLamp(true);break;
 case 1:Capture(TEXT("porch"));break;
 case 2:Try(0);break;
 case 3:UE_LOG(LogTemp,Display,TEXT("VISIT entered %s"),*GetActorLocation().ToString());P->SetControlRotation(FRotator(-7,-125,0));break;
 case 4:Capture(TEXT("room"));break;
 case 5:Try(0);Go(2000,-1710,2);break;
 case 6:Try(2);break;
 case 7:Capture(TEXT("search"));Try(7);break;
 case 8:Try(4);SetLamp(false);SetHour(22);break;
 case 9:Go(2560,-1530,3);break;
 case 10:Try(3);break;
 case 11:Capture(TEXT("bed"));break;
 case 12:Try(5);break;
 case 13:Capture(TEXT("radio"));break;
 case 14:Capture(TEXT("warm"));break;
 case 15:Go(2300,-1800,1);break;
 case 16:Try(1);break;
 case 17:Go(2300,-1941,1);break;
 case 18:Use(1);UE_LOG(LogTemp,Display,TEXT("VISIT blocked-close open=%d"),S->Bits&2);break;
 case 19:UE_LOG(LogTemp,Display,TEXT("VISIT exit %s bits=%d"),*GetActorLocation().ToString(), S->Bits);Go(2100,-1445,6);break;
 case 20:Try(6);break;
 case 21:UKismetSystemLibrary::QuitGame(this,P,EQuitPreference::Quit,false);break;
 }
 return;
}
