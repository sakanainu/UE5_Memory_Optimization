#include "MyAosActor.h"

// Sets default values
AMyAosActor::AMyAosActor()
{
	// 毎フレーム Tick() を呼ぶ設定を「強制的に」有効化
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
}

// Called when the game starts or when spawned
void AMyAosActor::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Warning, TEXT("MyAosActorが生成され、BeginPlayが呼ばれました！"));
}

// Called every frame
void AMyAosActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// ★追加: Unreal Insightsのグラフに「MyAosActor_HeavyCalc」という名前で表示させるマクロ
	TRACE_CPUPROFILER_EVENT_SCOPE(MyAosActor_HeavyCalc);
	volatile float DummyResult = 0.0f;

	// Ryzen 9 9950X3Dをストールさせるための5000回ループ
	for (int32 i = 0; i < 5000; i++)
	{
		DummyResult += FMath::Sin(DeltaTime + static_cast<float>(i)) * FMath::Sqrt(static_cast<float>(i + 1));
	}
}