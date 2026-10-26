#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MySoaManager.generated.h"

UCLASS()
class AMySoaManager : public AActor
{
    GENERATED_BODY()

public:
    AMySoaManager();
    virtual void Tick(float DeltaTime) override;

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(EditAnywhere, Category = "Optimization")
    int32 ActorCount = 10000;

    // ==========================================================
    // SoA (Structure of Arrays) の中核データ構造
    // ==========================================================

    // ① 計算に【必ず使う】データ（連続したメモリブロックとして個別に確保）
    // FVector3f は 12 Bytes。10,000体でジャスト 120 KB。
    TArray<FVector3f> Positions;
    TArray<FVector3f> Velocities;

    // ② 計算に【使わない】データ（別の配列に隔離し、キャッシュ汚染を防ぐ）
    TArray<FQuat4f> Rotations; // 描画時のみ使用
    TArray<int32>   Healths;   // ダメージ判定時のみ使用
    TArray<bool>    bIsActive; // フラグ類
};