#include "MedKit.h"

// Sets default values
AMedKit::AMedKit()
{
    OnActorBeginOverlap.AddDynamic(this, &AMedKit::OnOverlap);
}

void AMedKit::OnOverlap(AActor* MyOverlappedActor, AActor* OtherActor)
{
    if ( (OtherActor != nullptr ) && (OtherActor != this) )
    {
        MyCharacter = Cast<AUnrealCPPCharacter>(OtherActor);

        if (MyCharacter && MyCharacter->GetHealth() < 1.0f)
        {
            MyCharacter->UpdateHealth(100.0f);
            Destroy();
        }
    }
}

// When the player health gets low the player wil have the option to pick up health throughout the game. The health will automatically increase back to full every time. 
