// Fill out your copyright notice in the Description page of Project Settings.


#include "DirectorPlataformas.h"
ADirectorPlataformas::ADirectorPlataformas() { PrimaryActorTick.bCanEverTick = false; }
AEnemigoConfigurable* ADirectorPlataformas::ConstruirEnemigoVanguardia() { if (!BuilderEnemigo) return nullptr; BuilderEnemigo->BuildEscudo(); BuilderEnemigo->BuildLaser(); return BuilderEnemigo->GetNaveEnemiga(); }
AEnemigoConfigurable* ADirectorPlataformas::ConstruirEnemigoAsaltoCompleto() { if (!BuilderEnemigo) return nullptr; BuilderEnemigo->BuildEscudo(); BuilderEnemigo->BuildMisil(); BuilderEnemigo->BuildLaser(); BuilderEnemigo->BuildTeletransportacion(); return BuilderEnemigo->GetNaveEnemiga(); 
}
