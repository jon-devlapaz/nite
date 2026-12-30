if(Woods::Testing()){
 auto *S=GetWorld()->GetGameState<AHollowSky>();if(!S)return;
 if(Elapsed<3)return;
 float T=Elapsed-3;
 if(Stage==0){UAudioMixerBlueprintLibrary::StartRecordingOutput(this,25);Stage++;}
 if(T<2 && GetActorLocation().Y>-1140)AddMovementInput(FVector(0,-1,0),1);
 if(T>2 && Stage==1){Use(0);Stage++;}
 if(T>3 && T<5 && GetActorLocation().Y>-1440)AddMovementInput(FVector(0,-1,0),1);
 if(T>5 && Stage==2){P->SetControlRotation(FRotator(-5,90,0));Stage++;}
 if(T>6 && Stage==3){Use(0);SetHour(22);S->EventIn=1;Stage++;}
 if(T>8 && Stage==4){UE_LOG(LogTemp,Display,TEXT("GROVE seal=%.2f at %s"),S->ShelterMix,*GetActorLocation().ToString());Stage++;}
 if(T>13 && Stage==5){ReturnToRoad();SetHour(17);P->SetControlRotation(FRotator(0,90,0));S->EventIn=.8;Stage++;}
 if(T>14 && T<18)AddMovementInput(FVector(0,1,0),1);
 if(T>19 && Stage==6){UAudioMixerBlueprintLibrary::StopRecordingOutputToAnyPath(this,EAudioRecordingExportType::WavFile,TEXT("Listen"),FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("Verification")));Stage++;}
 if(T>22)UKismetSystemLibrary::QuitGame(this,P,EQuitPreference::Quit,false);
 return;
}
