// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemigoConfigurable.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AEnemigoConfigurable::AEnemigoConfigurable() {
    PrimaryActorTick.bCanEverTick = false;
    bTieneEscudo = false; bTieneMisil = false; bTieneLaser = false; bTieneTeletransportacion = false;
    MallaNave = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaNave")); RootComponent = MallaNave;
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Game/TwinStick/Meshes/TwinStickUFO.TwinStickUFO'"));
    if (MeshAsset.Succeeded()) MallaNave->SetStaticMesh(MeshAsset.Object);
}
void AEnemigoConfigurable::MostrarConfiguracion() {
    FString Comp = TEXT("BUILDER -> Enemigo con: ");
    if (bTieneEscudo) Comp += TEXT("[Escudo] "); if (bTieneMisil) Comp += TEXT("[Misil] ");
    if (bTieneLaser) Comp += TEXT("[Láser] "); if (bTieneTeletransportacion) Comp += TEXT("[Teleport] ");
    UE_LOG(LogTemp, Warning, TEXT("%s"), *Comp);
}