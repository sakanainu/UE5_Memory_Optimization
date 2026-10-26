#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MySimdManager.generated.h"

UCLASS()
class CPPMEMORYARCH_API AMySimdManager : public AActor
{
    GENERATED_BODY()

public:
    AMySimdManager();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    // --- 従来のSoAデータ ---
    UPROPERTY(VisibleAnywhere, Category = "SIMD Data")
    TArray<float> PosX;

    UPROPERTY(VisibleAnywhere, Category = "SIMD Data")
    TArray<float> PosY;

    UPROPERTY(VisibleAnywhere, Category = "SIMD Data")
    TArray<float> PosZ;

    UPROPERTY(VisibleAnywhere, Category = "SIMD Data")
    TArray<float> VelX;

    UPROPERTY(VisibleAnywhere, Category = "SIMD Data")
    TArray<float> VelY;

    UPROPERTY(VisibleAnywhere, Category = "SIMD Data")
    TArray<float> VelZ;

    // --- 新規：比較用のAoSデータ ---
    UPROPERTY(VisibleAnywhere, Category = "SIMD Data")
    TArray<FVector> AosPositions;

    UPROPERTY(VisibleAnywhere, Category = "SIMD Data")
    TArray<FVector> AosVelocities;


    // 管理するActorの数（今回も1万体に設定します）
    UPROPERTY(EditAnywhere, Category = "SIMD Settings")
    int32 ActorCount = 10000;
};