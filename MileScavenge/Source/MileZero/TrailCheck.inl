if(FParse::Param(FCommandLine::Get(),TEXT("trailcheck"))){
 auto *S=GetWorld()->GetGameState<AHollowSky>();
 auto Go=[&](FVector V){SetActorLocation(V,false,nullptr,ETeleportType::TeleportPhysics);M->StopMovementImmediately();};
 auto Try=[&](int Id){auto End=Id<Cabin::Count?Cabin::Point[Id]:Trail::Stock[Id-Cabin::Count].At+FVector(0,0,4);P->SetControlRotation((End-GetActorLocation()-FVector(0,0,77)).Rotation());UE_LOG(LogTemp,Display,TEXT("TRAIL want=%d got=%d location=%s"),Id,Target(),*GetActorLocation().ToString());if(Target()==Id)Use(Id);};
 auto Shot=[&](FString N){FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("Shots")/N+TEXT(".png")),false,false);};
 if(Elapsed<4+Stage*.92)return;
 switch(Stage++){
 case 0:Go({2000,-1710,200});SetLamp(true);break;
 case 1:Try(2);break;
 case 2:Shot(TEXT("drawer"));Try(7);break;
 case 3:Try(9);break;
 case 4:Try(10);break;
 case 5:Consume(0);Go({2560,-1530,200});break;
 case 6:Try(3);break;
 case 7:Try(8);break;
 case 8:Try(11);break;
 case 9:Go({-3080,1770,150});SetHour(16);SetLamp(false);P->SetControlRotation(FRotator(-13,108,0));break;
 case 10:Shot(TEXT("camp"));break;
 case 11:Try(15);break;
 case 12:Shot(TEXT("watch"));Try(14);break;
 case 13:Try(13);break;
 case 14:Try(12);break;
 case 15:Try(16);break;
 case 16:Try(17);break;
 case 17:Go({-3280,2030,200});break;
 case 18:Try(18);break;
 case 19:Try(19);break;
 case 20:Try(20);break;
 case 21:Try(21);break;
 case 22:Try(22);break;
 case 23:Try(23);break;
 case 24:Try(24);UE_LOG(LogTemp,Display,TEXT("TRAIL end mask=%d load=%d food=%.1f"),S->Taken,Trail::Load(Bag),Vitals[0]);break;
 case 25:Pack=true;Shot(TEXT("pack"));break;
 case 26:Pack=false;Consume(1);break;
 case 27:Try(22);break;
 case 28:UKismetSystemLibrary::QuitGame(this,P,EQuitPreference::Quit,false);break;
 }return;
}
