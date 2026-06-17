// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TLista.h" 
#include "GeneradorLaberinto.generated.h"

class ABloque;

UCLASS()
class NAVESUSFX2026_API AGeneradorLaberinto : public AActor
{
	GENERATED_BODY()

public:
	AGeneradorLaberinto();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// === CONFIGURACIÓN ORIGINAL QUE SÍ MOSTRABA LOS BLOQUES ===
	const int32 Filas = 10;
	const int32 Columnas = 10;
	const float TamCelda = 150.f;

	// === AJUSTE DE ALTURA FÍSICA CRÍTICO ===
	// Regresamos a tus coordenadas originales (-750, -750), pero bajamos la altura Z a 0.f
	// para que el laberinto se genere en el suelo absoluto y deje el espacio aéreo libre
	// para que tu nave avance, retroceda y se mueva a los costados sin rozar las cajas.
	FVector UbicacionOrigen = FVector(-750.f, -750.f, 0.f);

public:
	// Contenedor plantilla para guardar las referencias de los bloques físicos
	TLista<ABloque*> ListaBloquesEscenario;

	// Contenedor plantilla para registrar los vectores de caminos caminables
	TLista<FVector> ListaCaminosDisponibles;

	void GenerarEscenarioConRutas();
	bool EsPosicionCaminable(const FVector& PosicionMundo, float Tolerancia = 100.f) const;

public:
	virtual void Tick(float DeltaTime) override;
};