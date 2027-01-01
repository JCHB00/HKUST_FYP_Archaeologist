// Fill out your copyright notice in the Description page of Project Settings.


#include "CollectInteraction.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "EngineUtils.h"
#include "Camera/PlayerCameraManager.h"
#include "CollisionQueryParams.h"
#include "DrawDebugHelpers.h"
#include "Engine/HitResult.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"

#include "../DigInteractionComponent.h"
#include "ArtifactExposureComponent.h"
#include "../DigSite.h"
#include "../ArtifactBase.h"

// Sets default values for this component's properties
UCollectInteraction::UCollectInteraction()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;
    //不需要tick 事件

	// ...
}


// Called when the game starts
void UCollectInteraction::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UCollectInteraction::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

/*
===================================================Key Function=====================================================
*/

//需要Call輔助函數和暴露判定+文物倉庫
void UCollectInteraction::TryCollect()
{
	AActor* Owner = GetOwner();
	UDigInteractionComponent* Dig;
	if(Owner)
	{
		Dig = Owner->FindComponentByClass<UDigInteractionComponent>();//查是否有對應的Component
	}
	else
	{
		Dig = nullptr;
	}

	if(!Dig)
	{
		return;//沒有就終止
	}

	FHitResult Hit;
	if(!Dig->ProbeAim(Hit))//調用DigInteraction 的函數進行射綫檢測
	{
		return;//沒有擊中目標就return
	}
    
	AActor* HitActor = Hit.GetActor();
	if (AArtifactBase* Artifact = Cast<AArtifactBase>(HitActor))
	{
		UArtifactExposureComponent* Exposure = Artifact->FindComponentByClass<UArtifactExposureComponent>();
		if (!Exposure)
		{
			return;
		}

		Exposure->CalculateExposureRatio(); // 更新最新暴露比例
		if (Exposure->CanCollect())//判定
		{
			Artifact->CollectToInventory(); // Call function 文物收入背包
		}
		else
		{
			return;
		}
	}
}
