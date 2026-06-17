// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BuilderNaveEnemiga.h"
#include "BuilderNaveInvasora.generated.h"

UCLASS()
class NAVESUSFX2026_API ABuilderNaveInvasora : public AActor, public IBuilderNaveEnemiga
{
    GENERATED_BODY()
public:
    ABuilderNaveInvasora();

    // CORREGIDO: Aquí solo se declara el método (termina en punto y coma). Se eliminó la definición inline.
    virtual void BuildEscudo() override;
    virtual void BuildMisil() override;
    virtual void BuildLaser() override;
    virtual void BuildTeletransportacion() override;

    virtual AEnemigoConfigurable* GetNaveEnemiga() override;

private:
    UPROPERTY()
    AEnemigoConfigurable* NaveEnemiga;
};