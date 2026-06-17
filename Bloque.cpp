// Fill out your copyright notice in the Description page of Project Settings.

#include "Bloque.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
ABloque::ABloque()
{
	PrimaryActorTick.bCanEverTick = false;

	// Inicializamos el componente de malla estática
	MeshBloque = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshBloque"));
	RootComponent = MeshBloque;

	// Intentamos cargar el cubo del Starter Content
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaBloque(
		TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cube.Shape_Cube'")
	);

	if (MallaBloque.Succeeded())
	{
		MeshBloque->SetStaticMesh(MallaBloque.Object);
	}
	else
	{
		// RESPALDO: Si no encuentra el Starter Content, usa el cubo nativo del motor
		static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaMotor(TEXT("StaticMesh'/Engine/BasicShapes/Cube.Cube'"));
		if (MallaMotor.Succeeded())
		{
			MeshBloque->SetStaticMesh(MallaMotor.Object);
		}
	}

	MeshBloque->SetVisibility(true);
	MeshBloque->SetHiddenInGame(false);

	// ============================================================================
	// CORRECCIÓN CRÍTICA DE FISICAS PARA BENJI
	// ============================================================================
	// 1. Bloqueamos colisiones físicas y lógicas
	MeshBloque->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	MeshBloque->SetCollisionProfileName(TEXT("BlockAll"));

	// 2. CONGELAMOS EL BLOQUE EN EL ESPACIO: Impide que caiga o empuje cosas abajo del mapa
	MeshBloque->SetSimulatePhysics(false);
	MeshBloque->SetEnableGravity(false);

	// Modificamos la escala: 1.0f en X e Y para el tamaño de celda, y una altura normal (1.0f) para que sea un muro real
	MeshBloque->SetWorldScale3D(FVector(1.0f, 1.0f, 1.0f));
}

void ABloque::BeginPlay()
{
	Super::BeginPlay();
}

void ABloque::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}