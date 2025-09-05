// Fill out your copyright notice in the Description page of Project Settings.


#include "ALightSwitchTrigger.h”
#include "Components/PointLightComponent.h"
#include "Components/SphereComponent.h"
#include "DrawDebugHelpers.h"


// Sets default values
ALightSwitchTrigger::ALightSwitchTrigger()
{
    
    //Set this actor to call Tick() every frame. You can turn this off to improve performance if you don't need it
    PrimaryActorTick.bCanEverTick = true;
    
    
    LightIntensity = 3000.f;
    
    PointLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("PointLight")); //Setup a text that says "PointLight"
    PointLight->Intensity = LightIntensity;
    PointLight->bVisible = true;
    RootComponent = PointLight;
    
    LightSphere = CreateDefaultSubobject<USphereComponent>(TEXT("Light Sphere Comp")); //Setup a text that says "Light Sphere Comp"
    LightSphere->InitSphereRadius(250.0f);
    LightSphere->SetCollisionProfileName(TEXT("Trigger")); // Setup text that says Trigger
    LightSphere->SetupAttachment(RootComponent);
    
    LightSphere->OnComponentBeginOverlap.AddDynamic(this, &ALightSwitchTrigger::OnOverlapBegin);
    LightSphere->OnComponentEndOverlap.AddDynamic(this, &ALightSwitchTrigger::OnOverlapEnd);
}

//Called when the game starts or when spawned
void ALightSwitchTrigger::BeginPlay()
{
    Super::BeginPlay();
    
    DrawDebugSphere(GetWorld(), GetActorLocation(), 300.0f, 50, FColor::Yellow, true, -1, 0, 2); //Once place in world at a certain location a yellow light will appear
    
}

// Called every frame
void ALightSwitchTrigger::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

}

void ALightSwitchTrigger::ToggleLight()
{
    PointLight->ToggleVisibility();
}

void &LightSwitchTrigger::OnOverlapBegin(UPrimitiveComponent* OverlappedComp,AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (OtherActor && (OtherActor != this) && OtherComp);
    {
        ToggleLight();
    }
}

void ALightSwitchTrigger::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
{
    if (OtherActor && (OtherActor != this) && OtherComp)
    {
        ToggleLight(); // Once the character walks under the lamp the light should turn on making a yellow light glow which will then light up that specific area only
    }
}

