// Copyright Epic Games, Inc. All Rights Reserved.

#include "NavesUSFX2026GameMode.h"
#include "NavesUSFX2026Pawn.h"
#include "GeneradorLaberinto.h"
#include "Engine/World.h"
#include "Bloque.h"
#include "Bonus.h" 
#include "EnemigoAnimal.h"
#include "DirectorPlataformas.h"
#include "BuilderNaveInvasora.h"
#include "HabilidadJugador.h"
#include "DecoradorEscudo.h"
#include "DecoradorDobleDisparo.h"
#include "GameFramework/PlayerController.h"

ANavesUSFX2026GameMode::ANavesUSFX2026GameMode()
{
	DefaultPawnClass = ANavesUSFX2026Pawn::StaticClass();
	GeneradorLaberintoInstancia = nullptr;
}

void ANavesUSFX2026GameMode::BeginPlay()
{
	Super::BeginPlay();

	UWorld* World = GetWorld();
	if (!World) return;

	// 1. Generamos el laberinto estático en el suelo
	GeneradorLaberintoInstancia = World->SpawnActor<AGeneradorLaberinto>(AGeneradorLaberinto::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);

	ABonus* BonusActual = ABonus::GetInstancia(World);

	// Enemigo básico en zona libre y altura aérea
	AEnemigoAnimal* EnemigoActual = World->SpawnActor<AEnemigoAnimal>(AEnemigoAnimal::StaticClass(), FVector(0.f, 200.f, 60.f), FRotator::ZeroRotator);

	// UBICACIÓN DE SEGURIDAD PARA EL JUGADOR (Evita caer abajo del mapa)
	APawn* PlayerPawn = World->GetFirstPlayerController() ? World->GetFirstPlayerController()->GetPawn() : nullptr;
	if (PlayerPawn)
	{
		// CORREGIDO: (0, 0, 60.f) es el centro exacto de la arena. 
		// Al darle Z = 60.f garantizamos que esté ARRIBA del escenario y no abajo.
		PlayerPawn->SetActorLocation(FVector(0.f, 0.f, 60.f));
	}

	// 2. Patrón Builder (Naves Enemigas)
	ADirectorPlataformas* Director = World->SpawnActor<ADirectorPlataformas>(ADirectorPlataformas::StaticClass());
	ABuilderNaveInvasora* BuilderBase = World->SpawnActor<ABuilderNaveInvasora>(ABuilderNaveInvasora::StaticClass());

	if (Director && BuilderBase)
	{
		Director->SetBuilder(BuilderBase);

		AEnemigoConfigurable* NaveVanguardia = Director->ConstruirEnemigoVanguardia();
		if (NaveVanguardia)
		{
			// Posicionada en una zona aérea libre en el pasillo lateral
			NaveVanguardia->SetActorLocation(FVector(-300.f, 300.f, 60.f));
			NaveVanguardia->MostrarConfiguracion();
		}

		AEnemigoConfigurable* NaveBoss = Director->ConstruirEnemigoAsaltoCompleto();
		if (NaveBoss)
		{
			// Posicionado en el pasillo opuesto a altura aerea
			NaveBoss->SetActorLocation(FVector(300.f, -300.f, 60.f));
			NaveBoss->MostrarConfiguracion();
		}
	}

	// 3. Patrón Decorator (Habilidades)
	if (PlayerPawn)
	{
		IHabilidadJugador* JugadorBase = Cast<IHabilidadJugador>(PlayerPawn);
		if (JugadorBase)
		{
			JugadorBase->ActivarEfecto();

			ADecoradorEscudo* ConEscudo = World->SpawnActor<ADecoradorEscudo>(ADecoradorEscudo::StaticClass());
			if (ConEscudo)
			{
				ConEscudo->SetJugadorObjetivo(JugadorBase);

				ADecoradorDobleDisparo* SuperPotenciado = World->SpawnActor<ADecoradorDobleDisparo>(ADecoradorDobleDisparo::StaticClass());
				if (SuperPotenciado)
				{
					SuperPotenciado->SetJugadorObjetivo(ConEscudo);
					SuperPotenciado->ActivarEfecto();
				}
			}
		}
	}
}

void ANavesUSFX2026GameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}