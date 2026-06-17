// Fill out your copyright notice in the Description page of Project Settings.

#include "EnemigoAnimal.h"
#include "Engine/StaticMesh.h"
#include "Bonus.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/SkeletalMeshComponent.h"

AEnemigoAnimal::AEnemigoAnimal()
{
    PrimaryActorTick.bCanEverTick = true;

    // Código de inicialización de la malla del esqueleto (Activa las rutas si dispones de los assets)
    /*
    static ConstructorHelpers::FObjectFinder<USkeletalMesh> ObjetoEsqueletoEnemigo(
        TEXT("SkeletalMesh'/Game/QuadrapedCreatures/Barghest/Meshes/BARGHEST_Skeleton.BARGHEST_Skeleton'"));

    if (ObjetoEsqueletoEnemigo.Succeeded() && GetMesh())
    {
        GetMesh()->SetSkeletalMesh(ObjetoEsqueletoEnemigo.Object);
        GetMesh()->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName);
        GetMesh()->SetVisibility(true);
        GetMesh()->SetHiddenInGame(false);
    }
    */
}

void AEnemigoAnimal::MoverBonus()
{
    ABonus* Bonus = ABonus::GetInstancia(GetWorld());
    if (Bonus)
    {
        Bonus->SetActorLocation(FVector(0.0f, 0.0f, 250.0f));
    }
}

void AEnemigoAnimal::BeginPlay()
{
    Super::BeginPlay();
    FTimerHandle TimerHandle;
    GetWorldTimerManager().SetTimer(TimerHandle, this, &AEnemigoAnimal::MoverBonus, 5.0f, false);
}

void AEnemigoAnimal::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void AEnemigoAnimal::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
}
