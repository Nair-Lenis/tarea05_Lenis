// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemigo.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AEnemigo::AEnemigo()
{
	PrimaryActorTick.bCanEverTick = true;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaEnemigoNave(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_QuadPyramid.Shape_QuadPyramid'"));

	mallaEnemigo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaEnemigo"));
	RootComponent = mallaEnemigo;
	mallaEnemigo->SetCollisionProfileName(UCollisionProfile::PhysicsActor_ProfileName);
	mallaEnemigo->SetStaticMesh(MallaEnemigoNave.Object);
}

void AEnemigo::BeginPlay()
{
	Super::BeginPlay();
	// CORREGIDO: Se eliminó la llamada duplicada a CreateDefaultSubobject que causaba la destrucción del Actor en tiempo de ejecución.
}

void AEnemigo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
