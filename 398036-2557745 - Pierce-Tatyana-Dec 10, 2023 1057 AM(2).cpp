// Fill out your copyright notice in the Description page of Project Settings.


#include "CameraDirector.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ACameraDirector::ACameraDirector()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ACameraDirector::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACameraDirector::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    
    const float TimeBetweenCameraChange = 2.0f;
    const float SmoothBlendTime = 0.75f;
    
    TimeToNextCameraChange = DeltaTime; //set up a time it take for the camera to switch
    
    if(TimeToNextCameraChange <= 0.0f) // amount of time it should take to change cameras
    {
        TimeToNextCameraChange -= TimeBetweenCameraChange;  //switch between camera
        
        APlayerController* OurPlayerController = UGameplayStatics::GetPlayerController(this, 0);
        if(OurPlayerController)
        {
            
            if(CameraTwo && (OurPlayerController->GetViewTarget() == CameraOne))
            {
                OurPlayerController->SetViewTargetWithBlend(CameraTwo, SmoothBlendTime); //blend smoothly to camera two
            } else if (CameraOne)
            {
                OurPlayerController->SetViewTarget(CameraOne);  //Cut to camera one
            }
            
        }
    }
}

// The game will start off in first person but throughout the game the player will have the option to switch from first person to third person. I started it off in first person becasue i prefer shooting games in first person. I know there are some people who prefer third person so they can get a view of everything. 



