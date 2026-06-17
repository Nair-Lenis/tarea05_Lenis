// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnemigoConfigurable.generated.h"

UCLASS()
class NAVESUSFX2026_API AEnemigoConfigurable : public AActor
{
    GENERATED_BODY()
public:
    AEnemigoConfigurable();
    bool bTieneEscudo; bool bTieneMisil; bool bTieneLaser; bool bTieneTeletransportacion;
    void MostrarConfiguracion();
private:
    UPROPERTY() UStaticMeshComponent* MallaNave;
};