// Fill out your copyright notice in the Description page of Project Settings.

#include "MyManager.h"
#include "MyAosActor.h"

// Sets default values
AMyManager::AMyManager()
{
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void AMyManager::BeginPlay()
{
	Super::BeginPlay();

	UWorld* World = GetWorld();
	if (World != nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("1万個のMyAosActorをメモリ上に散布します..."));

		for (int32 i = 0; i < 10000; i++)
		{
			World->SpawnActor<AMyAosActor>(AMyAosActor::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);
		}

		UE_LOG(LogTemp, Warning, TEXT("散布完了！"));
	}
}

// Called every frame
void AMyManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}