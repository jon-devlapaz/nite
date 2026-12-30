if(FParse::Param(FCommandLine::Get(),TEXT("modalcheck"))){
 auto *S=GetWorld()->GetGameState<AHollowSky>();
 if(!S || !Client || !Client->Viewport || !P->PlayerInput)return;
 auto Key=[&](FKey K,EInputEvent Evt,float Amt=1.f){
  P->InputKey(FInputKeyEventArgs(Client->Viewport,FInputDeviceId::CreateFromInternalId(0),K,Evt,Amt,false,FPlatformTime::Cycles64()));
 };
 auto Shot=[&](FString N){
  FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()/TEXT("Saved/Checks")/N+TEXT(".png")),false,false);
 };
 static float BaseYaw=0.f,BaseHour=0.f;
 // Step-driven through real APlayerController::InputKey so ARambler::Tick runs unchanged.
 if(Elapsed>=3.f+Stage*0.45f)switch(Stage++){
 case 0:
  BaseHour=S->Hour;
  UE_LOG(LogTemp,Display,TEXT("MODAL start pos=%s hour=%.2f yaw=%.3f paused=%d pack=%d cursor=%d"),*GetActorLocation().ToString(),S->Hour,P->GetControlRotation().Yaw,int(Paused),int(Pack),int(P->bShowMouseCursor));
  Key(EKeys::Three,IE_Pressed);
  break;
 case 1:
  Key(EKeys::Three,IE_Released);
  UE_LOG(LogTemp,Display,TEXT("MODAL bare-3 hour=%.2f (was %.2f) delta=%.2f"),S->Hour,BaseHour,FMath::Abs(S->Hour-BaseHour));
  Key(EKeys::R,IE_Pressed);
  break;
 case 2:
  Key(EKeys::R,IE_Released);
  UE_LOG(LogTemp,Display,TEXT("MODAL bare-R pos=%s"),*GetActorLocation().ToString());
  Key(EKeys::LeftAlt,IE_Pressed);
  Key(EKeys::R,IE_Pressed);
  break;
 case 3:
  Key(EKeys::R,IE_Released);
  Key(EKeys::LeftAlt,IE_Released);
  UE_LOG(LogTemp,Display,TEXT("MODAL alt-R pos=%s"),*GetActorLocation().ToString());
  Key(EKeys::B,IE_Pressed);
  break;
 case 4:
  Key(EKeys::B,IE_Released);
  UE_LOG(LogTemp,Display,TEXT("MODAL bare-B pos=%s"),*GetActorLocation().ToString());
  Key(EKeys::LeftAlt,IE_Pressed);
  Key(EKeys::B,IE_Pressed);
  break;
 case 5:
  Key(EKeys::B,IE_Released);
  Key(EKeys::LeftAlt,IE_Released);
  UE_LOG(LogTemp,Display,TEXT("MODAL alt-B pos=%s"),*GetActorLocation().ToString());
  Key(EKeys::Escape,IE_Pressed);
  break;
 case 6:
  Key(EKeys::Escape,IE_Released);
  BaseYaw=P->GetControlRotation().Yaw;
  UE_LOG(LogTemp,Display,TEXT("MODAL esc-open paused=%d pack=%d cursor=%d wasModal=%d wasCaptured=%d yaw=%.3f"),int(Paused),int(Pack),int(P->bShowMouseCursor),int(WasModal),int(WasCaptured),BaseYaw);
  Shot(TEXT("modal_pause"));
  Key(EKeys::MouseX,IE_Axis,120.f);
  break;
 case 7:
  UE_LOG(LogTemp,Display,TEXT("MODAL pause-mouse-delta=%.4f paused=%d cursor=%d"),FMath::Abs(P->GetControlRotation().Yaw-BaseYaw),int(Paused),int(P->bShowMouseCursor));
  Key(EKeys::Escape,IE_Pressed);
  break;
 case 8:
  Key(EKeys::Escape,IE_Released);
  UE_LOG(LogTemp,Display,TEXT("MODAL esc-resume paused=%d pack=%d cursor=%d wasModal=%d"),int(Paused),int(Pack),int(P->bShowMouseCursor),int(WasModal));
  Key(EKeys::Tab,IE_Pressed);
  break;
 case 9:
  Key(EKeys::Tab,IE_Released);
  BaseYaw=P->GetControlRotation().Yaw;
  UE_LOG(LogTemp,Display,TEXT("MODAL tab-open pack=%d paused=%d cursor=%d wasModal=%d wasCaptured=%d yaw=%.3f"),int(Pack),int(Paused),int(P->bShowMouseCursor),int(WasModal),int(WasCaptured),BaseYaw);
  Shot(TEXT("modal_pack"));
  Key(EKeys::MouseX,IE_Axis,120.f);
  break;
 case 10:
  UE_LOG(LogTemp,Display,TEXT("MODAL pack-mouse-delta=%.4f pack=%d cursor=%d"),FMath::Abs(P->GetControlRotation().Yaw-BaseYaw),int(Pack),int(P->bShowMouseCursor));
  Key(EKeys::Escape,IE_Pressed);
  break;
 case 11:
  Key(EKeys::Escape,IE_Released);
  UE_LOG(LogTemp,Display,TEXT("MODAL pack-esc-close pack=%d paused=%d cursor=%d wasModal=%d"),int(Pack),int(Paused),int(P->bShowMouseCursor),int(WasModal));
  Key(EKeys::LeftAlt,IE_Pressed);
  Key(EKeys::Three,IE_Pressed);
  break;
 case 12:
  Key(EKeys::Three,IE_Released);
  Key(EKeys::LeftAlt,IE_Released);
  UE_LOG(LogTemp,Display,TEXT("MODAL alt-3 hour=%.2f"),S->Hour);
  Shot(TEXT("modal_night"));
  break;
 case 13:
  Key(EKeys::Escape,IE_Pressed);
  break;
 case 14:
  Key(EKeys::Escape,IE_Released);
  UE_LOG(LogTemp,Display,TEXT("MODAL pre-quit paused=%d"),int(Paused));
  Key(EKeys::Q,IE_Pressed);
  break;
 case 15:
  Key(EKeys::Q,IE_Released);
  UE_LOG(LogTemp,Display,TEXT("MODAL ERROR quit did not trigger"));
  UKismetSystemLibrary::QuitGame(this,P,EQuitPreference::Quit,false);
  break;
 }
}
