// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BuilderNaveEnemiga.h"
#include "DirectorPlataformas.generated.h"

UCLASS()
class NAVESUSFX2026_API ADirectorPlataformas : public AActor
{
    GENERATED_BODY()
public:
    ADirectorPlataformas();
    void SetBuilder(IBuilderNaveEnemiga* NuevoBuilder) { BuilderEnemigo = NuevoBuilder; }
    AEnemigoConfigurable* ConstruirEnemigoVanguardia();
    AEnemigoConfigurable* ConstruirEnemigoAsaltoCompleto();
private:
    IBuilderNaveEnemiga* BuilderEnemigo;
};