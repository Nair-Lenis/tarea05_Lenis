// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HabilidadJugador.h"
#include "DecoradorHabilidad.generated.h"

UCLASS()
class NAVESUSFX2026_API ADecoradorHabilidad : public AActor, public IHabilidadJugador
{
    GENERATED_BODY()
public:
    ADecoradorHabilidad();
    void SetJugadorObjetivo(IHabilidadJugador* Objetivo) { ComponenteObjetivo = Objetivo; }
    virtual void ActivarEfecto() override;
protected:
    IHabilidadJugador* ComponenteObjetivo;
};