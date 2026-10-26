// Fill out your copyright notice in the Description page of Project Settings.

#include "MemoryTestActor.h"

// Sets default values
AMemoryTestActor::AMemoryTestActor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AMemoryTestActor::BeginPlay()
{
	Super::BeginPlay();

	// 1000万個のデータを準備（約40MBのメモリを確保）
	const int32 DataSize = 10000000;
	TArray<int32> SequentialData;
	TArray<int32> RandomIndices;
	SequentialData.SetNumUninitialized(DataSize);
	RandomIndices.SetNumUninitialized(DataSize);

	// データの初期化と、ランダムアクセスのための「バラバラなインデックス」を作成
	for (int32 i = 0; i < DataSize; i++)
	{
		SequentialData[i] = 1; // ダミーデータ
		RandomIndices[i] = FMath::RandRange(0, DataSize - 1);
	}

	UE_LOG(LogTemp, Warning, TEXT("--- メモリ階層パフォーマンステスト開始 ---"));

	// ==========================================
	// テスト1：連続アクセス（TLBヒット＆キャッシュヒット！）
	// ==========================================
	double StartTimeSeq = FPlatformTime::Seconds();
	int64 SumSeq = 0;

	for (int32 i = 0; i < DataSize; i++)
	{
		// メモリを端から順番に1個ずつ綺麗に読み込む
		SumSeq += SequentialData[i];
	}

	double EndTimeSeq = FPlatformTime::Seconds();
	UE_LOG(LogTemp, Warning, TEXT("【連続アクセス処理時間】: %f 秒"), EndTimeSeq - StartTimeSeq);

	// ==========================================
	// テスト2：ランダムアクセス（TLBミス＆キャッシュミス連発！）
	// ==========================================
	double StartTimeRand = FPlatformTime::Seconds();
	int64 SumRand = 0;

	for (int32 i = 0; i < DataSize; i++)
	{
		// メモリのあちこちに飛んでバラバラに読み込む
		SumRand += SequentialData[RandomIndices[i]];
	}

	double EndTimeRand = FPlatformTime::Seconds();
	UE_LOG(LogTemp, Error, TEXT("【ランダムアクセス処理時間】: %f 秒"), EndTimeRand - StartTimeRand);
}

// Called every frame
void AMemoryTestActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}