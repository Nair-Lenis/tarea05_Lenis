// Fill out your copyright notice in the Description page of Project Settings.


#include "DecoradorHabilidad.h"

ADecoradorHabilidad::ADecoradorHabilidad() { PrimaryActorTick.bCanEverTick = false; ComponenteObjetivo = nullptr; }
void ADecoradorHabilidad::ActivarEfecto() { if (ComponenteObjetivo) { ComponenteObjetivo->ActivarEfecto(); } }