// Fill out your #pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Cube.generated.h"

UCLASS()
class ONHIT_API ACube : public AActor
{
    GENERATED_BODY()

public:
    // Sets default values for this actor's properties
    ACube();

protected:
    // Called when the game starts or when spawned
    virtual void BeginPlay() override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite) //Mesh for cube
    class UStaticMeshComponent* CubeMesh;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite) //Material for cube
    UMaterialInstance* CubeMaterial;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite) // When the cube takes on damage the material will change
    UMaterialInstance* DamagedCubeMaterial;

    FTimerHandle DamageTimer;

    void OnTakeDamage(); //  allow the cube to take damage

    void ResetDamage(); // Allow the damage to reset 

    UFUNCTION()
    void OnComponentHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

public:
    // Called every frame
    virtual void Tick(float DeltaTime) override;

};
