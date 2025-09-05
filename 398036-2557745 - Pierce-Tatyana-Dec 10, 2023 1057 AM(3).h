#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UnrealCPPCharacter.h"
#include "MedKit.generated.h"

UCLASS()
class UNREALCPP_API AMedKit : public AActor
{
    GENERATED_BODY()
    
public:
    // Sets default values for this actor's properties
    AMedKit();

public:

    UFUNCTION()
    void OnOverlap(AActor* MyOverlappedActor, AActor* OtherActor);

    UPROPERTY(EditAnywhere)
    AUnrealCPPCharacter* MyCharacter;
    
};
