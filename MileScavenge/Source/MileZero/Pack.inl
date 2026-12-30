    const FLinearColor Mint(.27,.79,.68),Night(.007,.019,.021,.97),Slate(.024,.056,.058),Muted(.36,.46,.45),Red(1,.23,.1);
    auto Panel=[&](float X,float Y,float Width,float Height,FLinearColor Tint){DrawRect(Tint,X*U,Y*U,Width*U,Height*U);};
    auto Hover=[&](float X,float Y,float Width,float Height){
        float MX=0,MY=0;auto *PC=GetOwningPlayerController();
        if(!PC || !PC->GetMousePosition(MX,MY))return false;
        float SX=MX/U,SY=MY/U;return SX>=X && SX<=X+Width && SY>=Y && SY<=Y+Height;
    };
    if(P->Pulse>0) DrawRect(FLinearColor(1,.55,.06,.16*P->Pulse*P->Pulse),0,0,W,H);
    if(P->Paused){
        DrawRect(FLinearColor(0,.006,.008,.68),0,0,W,H);
        float X=W/U/2-240,Y=H/U/2-155;
        Panel(X,Y,480,310,Night);Panel(X,Y,480,3,Gold);
        Text(TEXT("PAUSED    /    HOLLOW CREEK"),X+36,Y+24,1.3,Ink);
        Text(TEXT("Time continues while paused."),X+36,Y+56,.92,Muted);
        bool OverResume=Hover(X+36,Y+96,408,50);
        Panel(X+36,Y+96,408,50,Slate);Panel(X+36,Y+96,OverResume?4:2,50,OverResume?Gold:Mint);
        Text(TEXT("RESUME"),X+56,Y+110,1.12,Ink);Text(TEXT("[ Esc ]"),X+364,Y+111,1.0,OverResume?Gold:Mint);
        bool OverQuit=Hover(X+36,Y+160,408,50);
        Panel(X+36,Y+160,408,50,Slate);Panel(X+36,Y+160,OverQuit?4:2,50,OverQuit?Red:Muted);
        Text(TEXT("QUIT GAME"),X+56,Y+174,1.12,OverQuit?Red:Ink);Text(TEXT("[ Q ]"),X+378,Y+175,1.0,OverQuit?Red:Gold);
        Text(TEXT("Alt+B  Cabin      Alt+R  Road      Alt+1-4  Time"),X+36,Y+236,.9,Gold);
        Text(TEXT("- / +  Mouse speed      M  Birds      Tab / I  Pack"),X+36,Y+262,.9,Mint);
        return;
    }
    if(P->Pack){
        DrawRect(FLinearColor(0,.006,.008,.59),0,0,W,H);
        float X=W/U/2-376,Y=H/U/2-227;
        Panel(X,Y,752,454,Night);Panel(X,Y,752,3,Gold);
        Text(TEXT("FIELD PACK    /    HOLLOW CREEK"),X+26,Y+21,1.3,Ink);
        Text(FString::Printf(TEXT("%02d / 10   CARRIED"),Trail::Load(P->Bag)),X+561,Y+23,1,Gold);
        const TCHAR* Stats[]={TEXT("Hunger relief"),TEXT("Hydration"),TEXT("Flashlight"),TEXT("Health")};
        for(int J=0;J<12;J++){
            int N=P->Bag[J];float A=X+26+(J%4)*177,Z=Y+68+(J/4)*61;
            bool Over=J<9 && N && Hover(A,Z,169,54);
            Panel(A,Z,169,54,Slate);Panel(A,Z,Over?4:2,54,Over?(J<4?Mint:Gold):N?Gold:Muted);
            Text(Trail::Names[J],A+12,Z+7,1.06,N?Ink:Muted);
            Text(FString::Printf(TEXT("%02d"),N),A+131,Z+7,1.12,N?Gold:Muted);
            Text(J<4?FString::Printf(TEXT("[ %d ]  USE%s"),J+1,N?TEXT("  /  RMB DROP"):TEXT("")):FString(J<9?(N?TEXT("MATERIAL  /  RMB DROP"):TEXT("MATERIAL")):J==9?TEXT("TIME ADDED"):TEXT("EVIDENCE")),A+12,Z+30,.76,N?Mint:Muted);
            if(J<4){float V=P->Vitals[J];Text(Stats[J],A,Y+270,.97,Ink);Text(FString::Printf(TEXT("%.0f"),V),A+132,Y+270,.97,Gold);Panel(A,Y+299,163,5,Slate);Panel(A,Y+299,1.63*V,5,V<25?Red:Mint);}
        }
        Text(P->Bag[11]?TEXT("FIELD NOTE   /   They always knock three times."):TEXT("FIELD NOTE   /   Check the bedroom drawer."),X+26,Y+333,1,Ink);
        Text(P->NoteTime>0?P->Note:TEXT("Bulbs add 30 seconds. Evidence and bulbs take no space."),X+26,Y+363,1,Gold);
        Text(TEXT("TAB / ESC   Close       /       1 - 4 or LMB   Use       /       RMB or X   Discard"),X+26,Y+408,.94,Mint);return;
    }
    if(P->Watch || P->Alert>0 || P->Pulse>0){
        float X=W/U-336,Y=H/U-292;
        if(P->Alert>0)X+=2*FMath::Sin(P->Alert*66);
        Panel(X+67,Y-18,140,320,Slate);Panel(X-6,Y-6,286,208,Muted);Panel(X,Y,274,196,Night);
        int L=FMath::CeilToInt(FMath::Max(0.f,P->PrevLeft));FLinearColor Tone=L<=30?Red:L<=60?Gold:Mint;
        Text(L?TEXT("S U N S E T"):TEXT("N I G H T"),X+20,Y+17,1,Tone);
        Text(L?FString::Printf(TEXT("%02d : %02d"),L/60,L%60):FString(TEXT("-- : --")),X+18,Y+38,2.35,Tone);
        for(int J=0;J<20;J++)Panel(X+19+12*J,Y+91,9,7,J*12<L?Tone:Slate);
        for(int J=0;J<2;J++){
            FVector D=(J?Cabin::Point[0]:Trail::Stock[8].At)-P->GetActorLocation();float Bearing=FRotator::NormalizeAxis(D.Rotation().Yaw-P->GetControlRotation().Yaw);
            Text(FString::Printf(TEXT("%s    %3.0fm    %s %02.0f"),J?TEXT("HOME"):TEXT("CAMP"),D.Size2D()/100,FMath::Abs(Bearing)<6?TEXT("AHEAD"):Bearing<0?TEXT("LEFT"):TEXT("RIGHT"),FMath::Abs(Bearing)),X+19,Y+116+J*31,1,Ink);
        }
    }
    if(P->Lit || P->Vitals[2]<15) Text(FString::Printf(TEXT("BEAM    %.0f%%"),P->Vitals[2]),W/U-174,42,1,Mint);
    if(P->Vitals[0]<20 || P->Vitals[1]<20 || P->Vitals[3]<25)Text(TEXT("Exhaustion   /   Tab for supplies"),40,163,1,Red);
