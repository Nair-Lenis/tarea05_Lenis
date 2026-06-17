// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnemigoAnimal.generated.h"

UCLASS()
class NAVESUSFX2026_API AEnemigoAnimal : public ACharacter
{
	GENERATED_BODY()

public:
	AEnemigoAnimal();
	void MoverBonus();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// CORREGIDO: Se quitó la variable duplicada 'esqueletoEnemigo' ya que heredamos 'GetMesh()' nativamente de ACharacter.
};