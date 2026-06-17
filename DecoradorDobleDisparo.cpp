// Fill out your copyright notice in the Description page of Project Settings.


#include "DecoradorDobleDisparo.h"

ADecoradorDobleDisparo::ADecoradorDobleDisparo() { PrimaryActorTick.bCanEverTick = false; }
void ADecoradorDobleDisparo::ActivarEfecto() { Super::ActivarEfecto(); UE_LOG(LogTemp, Warning, TEXT("[DECORADOR] -> ¡SISTEMA MEJORADO: DOBLE DISPARO ACTIVO!")); 
}