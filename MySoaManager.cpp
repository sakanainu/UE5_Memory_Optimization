#include "MySoaManager.h"
/*
AMySoaManager::AMySoaManager()
{
    // Tickを有効化
    PrimaryActorTick.bCanEverTick = true;
}

void AMySoaManager::BeginPlay()
{
    Super::BeginPlay();

    // 【重要】動的なメモリ再確保（断片化）を防ぐため、最初に一括で連続領域を確保
    Positions.Init(FVector3f::ZeroVector, ActorCount);
    Velocities.Init(FVector3f(1.0f, 0.0f, 0.0f), ActorCount);

    // (他の不要データ群も同様に初期化...)
}

void AMySoaManager::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // ==========================================================
    // キャッシュラインとTLBを極限まで使い切る「黄金のループ」
    // ==========================================================

    // ポインタへのジャンプ（ページウォーク）が一切発生しない
    for (int32 i = 0; i < ActorCount; ++i)
    {
        Positions[i] += Velocities[i] * DeltaTime;
    }
}
*/

/*
void AMySoaManager::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // ==========================================================
    // 命令キャッシュ（I-Cache）に完全収束する連続ループ
    // ==========================================================

    // ゲーム開始からの経過時間を取得
    float Time = GetGameTimeSinceCreation();

    for (int32 i = 0; i < ActorCount; ++i)
    {
        // 【重い計算】三角関数（FMath::Sin）を利用して、上下（Z軸）に波打つ速度を計算
        // ※ i を足すことで、1万体が少しずつズレた美しい波を作る
        float Wave = FMath::Sin(Time + (float)i * 0.1f);
        Velocities[i].Z = Wave * 500.0f;

        // 位置の更新（連続メモリアクセスによるD-Cache 100%ヒット）
        Positions[i] += Velocities[i] * DeltaTime;
    }
}
*/
AMySoaManager::AMySoaManager()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AMySoaManager::BeginPlay()
{
    Super::BeginPlay();
    Positions.Init(FVector3f::ZeroVector, ActorCount);
    Velocities.Init(FVector3f::ZeroVector, ActorCount);
}

void AMySoaManager::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    float Time = GetGameTimeSinceCreation();
    for (int32 i = 0; i < ActorCount; ++i)
    {
        float Wave = FMath::Sin(Time + (float)i * 0.1f);
        Velocities[i].Z = Wave * 500.0f;
        Positions[i] += Velocities[i] * DeltaTime;
    }
}

