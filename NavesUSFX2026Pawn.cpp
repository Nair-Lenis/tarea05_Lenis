// Copyright Epic Games, Inc. All Rights Reserved.

#include "NavesUSFX2026Pawn.h"
#include "NavesUSFX2026Projectile.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/StaticMesh.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

const FName ANavesUSFX2026Pawn::MoveForwardBinding("MoveForward");
const FName ANavesUSFX2026Pawn::MoveRightBinding("MoveRight");
const FName ANavesUSFX2026Pawn::FireForwardBinding("FireForward");
const FName ANavesUSFX2026Pawn::FireRightBinding("FireRight");

ANavesUSFX2026Pawn::ANavesUSFX2026Pawn()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> ShipMesh(TEXT("/Game/TwinStick/Meshes/TwinStickUFO.TwinStickUFO"));
    ShipMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ShipMesh"));
    RootComponent = ShipMeshComponent;

    ShipMeshComponent->SetCollisionProfileName(UCollisionProfile::Pawn_ProfileName);
    ShipMeshComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    ShipMeshComponent->SetStaticMesh(ShipMesh.Object);

    static ConstructorHelpers::FObjectFinder<USoundBase> FireAudio(TEXT("/Game/TwinStick/Audio/TwinStickFire.TwinStickFire"));
    FireSound = FireAudio.Object;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->SetUsingAbsoluteRotation(true);
    CameraBoom->TargetArmLength = 1200.f;
    CameraBoom->SetRelativeRotation(FRotator(-80.f, 0.f, 0.f));
    CameraBoom->bDoCollisionTest = false;

    CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("TopDownCamera"));
    CameraComponent->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    CameraComponent->bUsePawnControlRotation = false;

    MoveSpeed = 1000.0f;
    GunOffset = FVector(200.f, 0.f, 0.f);
    FireRate = 0.1f;
    bCanFire = true;
}

void ANavesUSFX2026Pawn::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
    check(PlayerInputComponent);
    PlayerInputComponent->BindAxis(MoveForwardBinding);
    PlayerInputComponent->BindAxis(MoveRightBinding);
    PlayerInputComponent->BindAxis(FireForwardBinding);
    PlayerInputComponent->BindAxis(FireRightBinding);
}

void ANavesUSFX2026Pawn::Tick(float DeltaSeconds)
{
    const float ForwardValue = GetInputAxisValue(MoveForwardBinding);
    const float RightValue = GetInputAxisValue(MoveRightBinding);

    const FVector MoveDirection = FVector(ForwardValue, RightValue, 0.f).GetClampedToMaxSize(1.0f);
    const FVector Movement = MoveDirection * MoveSpeed * DeltaSeconds;

    if (Movement.SizeSquared() > 0.0f)
    {
        const FRotator NewRotation = Movement.Rotation();
        FHitResult Hit(1.f);
        RootComponent->MoveComponent(Movement, NewRotation, true, &Hit);

        if (Hit.IsValidBlockingHit())
        {
            const FVector Normal2D = Hit.Normal.GetSafeNormal2D();
            const FVector Deflection = FVector::VectorPlaneProject(Movement, Normal2D) * (1.f - Hit.Time);
            RootComponent->MoveComponent(Deflection, NewRotation, true);
        }
    }

    const float FireForwardValue = GetInputAxisValue(FireForwardBinding);
    const float FireRightValue = GetInputAxisValue(FireRightBinding);
    const FVector FireDirection = FVector(FireForwardValue, FireRightValue, 0.f);

    FireShot(FireDirection);
}

void ANavesUSFX2026Pawn::FireShot(FVector FireDirection)
{
    if (bCanFire == true)
    {
        if (FireDirection.SizeSquared() > 0.0f)
        {
            const FRotator FireRotation = FireDirection.Rotation();
            FVector SpawnLocation = GetActorLocation() + FireRotation.RotateVector(GunOffset);
            SpawnLocation.Z = 10.f;

            UWorld* const World = GetWorld();
            if (World != nullptr)
            {
                FActorSpawnParameters SpawnParams;
                SpawnParams.Owner = this;
                SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

                World->SpawnActor<ANavesUSFX2026Projectile>(ANavesUSFX2026Projectile::StaticClass(), SpawnLocation, FireRotation, SpawnParams);
            }

            bCanFire = false;
            GetWorldTimerManager().SetTimer(TimerHandle_ShotTimerExpired, this, &ANavesUSFX2026Pawn::ShotTimerExpired, FireRate);

            if (FireSound != nullptr)
            {
                UGameplayStatics::PlaySoundAtLocation(this, FireSound, GetActorLocation());
            }
        }
    }
}

void ANavesUSFX2026Pawn::ShotTimerExpired()
{
    bCanFire = true;
}

void ANavesUSFX2026Pawn::ActivarEfecto()
{
    UE_LOG(LogTemp, Log, TEXT("Pawn Jugador: Estado base normal sin power-ups activos."));
}