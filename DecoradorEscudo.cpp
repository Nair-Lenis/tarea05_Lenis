// Fill out your copyright notice in the Description page of Project Settings.


#include "DecoradorEscudo.h"

ADecoradorEscudo::ADecoradorEscudo() { PrimaryActorTick.bCanEverTick = false; }
void ADecoradorEscudo::ActivarEfecto() { Super::ActivarEfecto(); UE_LOG(LogTemp, Warning, TEXT("[DECORADOR] -> ¡ESCUDO MAGNETICO DEFENSA ACTIVA!")); 
}