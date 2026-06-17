// Fill out your copyright notice in the Description page of Project Settings.

#include "BuilderNaveInvasora.h"
#include "Engine/World.h"

ABuilderNaveInvasora::ABuilderNaveInvasora()
{
	PrimaryActorTick.bCanEverTick = false;
	NaveEnemiga = nullptr;
}

void ABuilderNaveInvasora::BuildEscudo()
{
	if (!NaveEnemiga) NaveEnemiga = GetWorld()->SpawnActor<AEnemigoConfigurable>(AEnemigoConfigurable::StaticClass());
	NaveEnemiga->bTieneEscudo = true;
}

void ABuilderNaveInvasora::BuildMisil()
{
	if (!NaveEnemiga) NaveEnemiga = GetWorld()->SpawnActor<AEnemigoConfigurable>(AEnemigoConfigurable::StaticClass());
	NaveEnemiga->bTieneMisil = true;
}

void ABuilderNaveInvasora::BuildLaser()
{
	if (!NaveEnemiga) NaveEnemiga = GetWorld()->SpawnActor<AEnemigoConfigurable>(AEnemigoConfigurable::StaticClass());
	NaveEnemiga->bTieneLaser = true;
}

void ABuilderNaveInvasora::BuildTeletransportacion()
{
	if (!NaveEnemiga) NaveEnemiga = GetWorld()->SpawnActor<AEnemigoConfigurable>(AEnemigoConfigurable::StaticClass());
	NaveEnemiga->bTieneTeletransportacion = true;
}

AEnemigoConfigurable* ABuilderNaveInvasora::GetNaveEnemiga()
{
	// Aquí se queda la lógica de entrega limpia para liberar la memoria del constructor
	AEnemigoConfigurable* NaveTerminada = NaveEnemiga;
	NaveEnemiga = nullptr;
	return NaveTerminada;
}