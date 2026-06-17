// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "EnemigoConfigurable.h"
#include "BuilderNaveEnemiga.generated.h"

UINTERFACE(MinimalAPI)
class UBuilderNaveEnemiga : public UInterface { GENERATED_BODY() };

class NAVESUSFX2026_API IBuilderNaveEnemiga
{
    GENERATED_BODY()
public:
    virtual void BuildEscudo() = 0; virtual void BuildMisil() = 0;
    virtual void BuildLaser() = 0; virtual void BuildTeletransportacion() = 0;
    virtual AEnemigoConfigurable* GetNaveEnemiga() = 0;
};