    const FLinearColor Mint(.27,.79,.68),Night(.007,.019,.021,.97),Slate(.024,.056,.058),Muted(.36,.46,.45),Red(1,.23,.1);
    auto Panel=[&](float X,float Y,float Width,float Height,FLinearColor Tint){DrawRect(Tint,X*U,Y*U,Width*U,Height*U);};
    if(P->Pulse>0) DrawRect(FLinearColor(1,.55,.06,.16*P->Pulse*P->Pulse),0,0,W,H);
    if(P->Pack){
        DrawRect(FLinearColor(0,.006,.008,.59),0,0,W,H);
        float X=W/U/2-376,Y=H/U/2-227;
        Panel(X,Y,752,454,Night);Panel(X,Y,752,3,Gold);
        Text(TEXT("FIELD PACK    /    HOLLOW CREEK"),X+26,Y+21,1.3,Ink);
        Text(FString::Printf(TEXT("%02d / 10   CARRIED"),Trail::Load(P->Bag)),X+561,Y+23,1,Gold);
        const TCHAR* Stats[]={TEXT("Hunger relief"),TEXT("Hydration"),TEXT("Flashlight"),TEXT("Health")};
        for(int J=0;J<12;J++){
            int N=P->Bag[J];float A=X+26+(J%4)*177,Z=Y+68+(J/4)*61;
            Panel(A,Z,169,54,Slate);Panel(A,Z,2,54,N?Gold:Muted);
            Text(Trail::Names[J],A+12,Z+7,1.06,N?Ink:Muted);
            Text(FString::Printf(TEXT("%02d"),N),A+131,Z+7,1.12,N?Gold:Muted);
            Text(J<4?FString::Printf(TEXT("[ %d ]   USE"),J+1):FString(J<9?TEXT("MATERIAL"):J==9?TEXT("TIME ADDED"):TEXT("EVIDENCE")),A+12,Z+30,.78,N?Mint:Muted);
            if(J<4){float V=P->Vitals[J];Text(Stats[J],A,Y+270,.97,Ink);Text(FString::Printf(TEXT("%.0f"),V),A+132,Y+270,.97,Gold);Panel(A,Y+299,163,5,Slate);Panel(A,Y+299,1.63*V,5,V<25?Red:Mint);}
        }
        Text(P->Bag[11]?TEXT("FIELD NOTE   /   They always knock three times."):TEXT("FIELD NOTE   /   Check the bedroom drawer."),X+26,Y+333,1,Ink);
        Text(P->NoteTime>0?P->Note:TEXT("Bulbs add 30 seconds. Evidence and bulbs take no space."),X+26,Y+363,1,Gold);
        Text(TEXT("TAB   Close       /       1 - 4   Use supply       /       Time continues while searching"),X+26,Y+408,.94,Mint);return;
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
