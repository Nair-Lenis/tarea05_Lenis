// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "HabilidadJugador.generated.h"

UINTERFACE(MinimalAPI, BlueprintType)
class UHabilidadJugador : public UInterface { GENERATED_BODY() };

class NAVESUSFX2026_API IHabilidadJugador
{
    GENERATED_BODY()
public:
    virtual void ActivarEfecto() = 0;
};