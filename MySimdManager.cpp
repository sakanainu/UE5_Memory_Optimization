#include "MySimdManager.h"
#include "Math/UnrealMathUtility.h"
#include "HAL/LowLevelMemTracker.h" // LLM_SCOPEを使用するために追加

// --- コンソール変数の定義（クラスの外側に書く） ---
static TAutoConsoleVariable<int32> CVarUseSoA(
    TEXT("MySimd.UseSoA"),
    1,                                   // デフォルト値 (1 = SoA, 0 = AoS)
    TEXT("0: Use AoS, 1: Use SoA\n"),
    ECVF_Default);


AMySimdManager::AMySimdManager()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AMySimdManager::BeginPlay()
{
    Super::BeginPlay();

    // ▼ 追加：ここから関数終了までのメモリ確保を「MySimdData」という独自タグで追跡する ▼
    LLM_SCOPE_BYNAME(TEXT("MySimdData"));

    // 1万体分のメモリ領域を、成分（X,Y,Z）ごとに完全に独立して一括確保します。
    // この Init() が呼ばれた瞬間、Memory Insights上に6本の「floatの連続した帯」が現れます。

    PosX.Init(0.0f, ActorCount);
    PosY.Init(0.0f, ActorCount);
    PosZ.Init(0.0f, ActorCount);

    VelX.Init(0.0f, ActorCount);
    VelY.Init(0.0f, ActorCount);
    VelZ.Init(0.0f, ActorCount);

    // --- 新規：AoS用の初期化 ---
    AosPositions.Init(FVector::ZeroVector, ActorCount);
    AosVelocities.Init(FVector::ZeroVector, ActorCount);
}

void AMySimdManager::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    float Time = GetGameTimeSinceCreation();

    // コンソール変数の値を読み取る (1ならSoA、0ならAoS)
    if (CVarUseSoA.GetValueOnGameThread() == 1)
    {
        // ▼ SoAの処理時間を「Calc_SoA」として計測 ▼
        TRACE_CPUPROFILER_EVENT_SCOPE(TEXT("Calc_SoA"));

        // SIMD用（真のSoA）に解体した配列を、通常のC++ループで計算します。
        // ※ ここを後ほど、AVX2（_mm256...）のIntrinsicsを使った8体同時処理に書き換えます。
        for (int32 i = 0; i < ActorCount; ++i)
        {
            // 以前のサイン波の計算を、Z成分（PosZ, VelZ）のみに適用
            float Wave = FMath::Sin(Time + (float)i * 0.1f);
            VelZ[i] = Wave * 500.0f;

            // ※改行が崩れていた部分（ * DeltaTime ）を修正しています
            PosZ[i] += VelZ[i] * DeltaTime;

            // XとYは今回は単純な移動に仮置き
            PosX[i] += VelX[i] * DeltaTime;
            PosY[i] += VelY[i] * DeltaTime;
        }
    }
    else
    {
        // ▼ AoSの処理時間を「Calc_AoS」として計測 ▼
        TRACE_CPUPROFILER_EVENT_SCOPE(TEXT("Calc_AoS"));

        for (int32 i = 0; i < ActorCount; ++i)
        {
            // AoS(FVector)を使った計算
            float Wave = FMath::Sin(Time + (float)i * 0.1f);
            AosVelocities[i].Z = Wave * 500.0f;
            AosPositions[i].Z += AosVelocities[i].Z * DeltaTime;

            AosPositions[i].X += AosVelocities[i].X * DeltaTime;
            AosPositions[i].Y += AosVelocities[i].Y * DeltaTime;
        }
    }
}