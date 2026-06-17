// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DecoradorHabilidad.h"
#include "DecoradorEscudo.generated.h"

UCLASS()
class NAVESUSFX2026_API ADecoradorEscudo : public ADecoradorHabilidad
{
    GENERATED_BODY()
public:
    ADecoradorEscudo();
    virtual void ActivarEfecto() override;
};
