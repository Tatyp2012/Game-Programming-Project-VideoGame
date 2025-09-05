#include "Cube.h"
#include "Kismet/GameplayStatics.h"
#include "OnHitProjectile.h"

// Sets default values
ACube::ACube()
{
    // Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = true;

    CubeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CubeMesh")); //create a text "CubeMesh"
    DamagedCubeMaterial = CreateDefaultSubobject<UMaterialInstance>(TEXT("DamageMaterial")); //Create a text "DamageMaterial"
    CubeMaterial = CreateDefaultSubobject<UMaterialInstance>(TEXT("CubeMaterial")); //Create a text that says "CubeMaterial"

    CubeMesh->SetSimulatePhysics(true);

}

// Called when the game starts or when spawned
void ACube::BeginPlay()
{
    Super::BeginPlay();
    CubeMesh->OnComponentHit.AddDynamic(this, &ACube::OnComponentHit); // Setup so the cube can take damage
}

void ACube::OnTakeDamage()
{
    CubeMesh->SetMaterial(0, DamagedCubeMaterial);
    GetWorld()->GetTimerManager().SetTimer(DamageTimer, this, &ACube::ResetDamage, 1.5f, false); // Once the cube is hit after 1.5 seconds it will return back to its natural color
}

void ACube::ResetDamage()
{
    CubeMesh->SetMaterial(0,CubeMaterial); // Cube material will go back to its original setting
}

void ACube::OnComponentHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{

    if (AOnHitProjectile* HitActor = Cast<AOnHitProjectile>(OtherActor))
    {
        UGameplayStatics::ApplyDamage(this, 20.0f, nullptr, OtherActor, UDamageType::StaticClass());
        OnTakeDamage();
    }
}

// Called every frame
void ACube::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

}

// There are blue cubes spreaded out throught out the game. In order for them to turn red you must shoot at them only. But the enemy can turn them back just by running into them. 
