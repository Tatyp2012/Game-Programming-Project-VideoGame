// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OrderVersion/EngineIncludeOrderVersion.Unreal5_1"
#include "LightSwitchTrigger.generated.h"

UCLASS()
class MYPROJECT11_API ALightSwitchTrigger : public AActor
{
    GENERATED_BODY()
    
public:
    /** point light component */
    UPROPERTY(VisibleAnywhere, Category = "Light Switch")
    class UPointLightComponent* PointLight;
    
    /** sphere component */
    UPROPERTY(VisibleAnywhere, Category = "Light Switch")
    class USphereComponent* LightSphere;
    
    UPROPERTY(VisibleAnywhere, Category = "Light Switch")
    float LightIntensity;
    
    /** Toggles the light component's visibility*/
    UFUNCTION()
    void ToggleLight();
    
    // Sets default values for this actor's properties
    ALightSwitchTrigger();
    
    /** called when something enters the sphere component */
    UFUNCTION()
    void OnOverlapBegin(UPrimitiveComponent* OverlappedComp,AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
    
    UFUNCTION()
    void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
    
   
    /** the desired intensity for the light */
    UPROPERTY(VisibleAnywhere, Category = "Switch Variables")
    float DesiredIntensity;
    
};
