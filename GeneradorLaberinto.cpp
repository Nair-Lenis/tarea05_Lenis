// Fill out your copyright notice in the Description page of Project Settings.

#include "GeneradorLaberinto.h"
#include "Bloque.h"
#include "Engine/World.h"

AGeneradorLaberinto::AGeneradorLaberinto()
{
	PrimaryActorTick.bCanEverTick = false;

	// Asentamos el origen en Z = 0.f para que los bloques descansen sobre el suelo gris
	UbicacionOrigen = FVector(-750.f, -750.f, 0.f);
}

void AGeneradorLaberinto::BeginPlay()
{
	Super::BeginPlay();
	GenerarEscenarioConRutas();
}

void AGeneradorLaberinto::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	ListaBloquesEscenario.Vaciar();
	ListaCaminosDisponibles.Vaciar();
	Super::EndPlay(EndPlayReason);
}

void AGeneradorLaberinto::GenerarEscenarioConRutas()
{
	UWorld* World = GetWorld();
	if (!World) return;

	ListaBloquesEscenario.Vaciar();
	ListaCaminosDisponibles.Vaciar();

	FActorSpawnParameters SpawnParams;
	// Forzamos a que si hay algo estorbando en la posición, el bloque igual se cree sin alterar mallas
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	for (int32 F = 0; F < Filas; ++F)
	{
		for (int32 C = 0; C < Columnas; ++C)
		{
			// El laberinto se dibuja plano sobre el piso gris
			FVector PosicionCelda = UbicacionOrigen + FVector(F * TamCelda, C * TamCelda, 0.f);

			if (F == 0 || F == Filas - 1 || C == 0 || C == Columnas - 1 || (F % 2 == 0 && C % 2 == 0))
			{
				// CORREGIDO: Los bloques nacen perfectamente estables
				ABloque* NuevoBloque = World->SpawnActor<ABloque>(ABloque::StaticClass(), PosicionCelda, FRotator::ZeroRotator, SpawnParams);
				if (NuevoBloque)
				{
					ListaBloquesEscenario.Insertar(NuevoBloque);
				}
			}
			else
			{
				// Guardamos el camino libre
				ListaCaminosDisponibles.Insertar(PosicionCelda);
			}
		}
	}
}

bool AGeneradorLaberinto::EsPosicionCaminable(const FVector& PosicionMundo, float Tolerancia) const
{
	for (int32 i = 0; i < ListaCaminosDisponibles.GetSize(); ++i)
	{
		FVector CaminoPos;
		if (ListaCaminosDisponibles.Obtener(i, CaminoPos))
		{
			if (FVector::DistXY(PosicionMundo, CaminoPos) < Tolerancia)
			{
				return true;
			}
		}
	}
	return false;
}

void AGeneradorLaberinto::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}