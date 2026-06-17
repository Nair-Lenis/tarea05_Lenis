// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DecoradorHabilidad.h"
#include "DecoradorDobleDisparo.generated.h"

UCLASS()
class NAVESUSFX2026_API ADecoradorDobleDisparo : public ADecoradorHabilidad
{
    GENERATED_BODY()
public:
    ADecoradorDobleDisparo();
    virtual void ActivarEfecto() override;
};