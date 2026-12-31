// Fill out your copyright notice in the Description page of Project Settings.


#include "CollectInteraction.h"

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
void UCollectInteraction::::TryCollect()
{
    //需要Call輔助函數和暴露判定+文物倉庫
}

bool UCollectInteraction::GetViewPoint(FVector& OutLocation, FRotator& OutRotation) const
{
    //復用DigInteractionComponent.cpp的代碼
    // 
    // 目标：给出"玩家此刻真正看到的位置和朝向"。
    //   这个项目有两台相机（Camera1 站立 / Camera2 蹲下），按 C 切换，
    //   所以不能自己按 BaseEyeHeight 算，必须问 PlayerCameraManager 现在用的是哪台。

    const AActor* OwnerActor = GetOwner();
    if (!OwnerActor)
    {
        return false;
    }

    if (const APawn* Pawn = Cast<APawn>(OwnerActor))
    {
        if (const APlayerController* PC = Cast<APlayerController>(Pawn->GetController()))
        {
            if (PC->PlayerCameraManager)
            {
                OutLocation = PC->PlayerCameraManager->GetCameraLocation();
                OutRotation = PC->PlayerCameraManager->GetCameraRotation();
                return true;
            }
        }
    }

    // 兜底：AI 控制、编辑器预览、还没有 Controller 的时候。
    OwnerActor->GetActorEyesViewPoint(OutLocation, OutRotation);
    return true;
}

bool UCollectInteraction::ProbeAim(FHitResult& OutHit) const
{
    FVector ViewLocation = FVector::ZeroVector;
    FRotator ViewRotation = FRotator::ZeroRotator;
    if (!GetViewPoint(ViewLocation, ViewRotation))
    {
        return false;
    }

    const FVector End = ViewLocation + ViewRotation.Vector() * (double)DigDistance;
    return ProbeAimFromRay(ViewLocation, End, OutHit);
}

bool UCollectInteraction::ProbeAimFromRay(FVector Start, FVector End, FHitResult& OutHit) const
{
    UWorld* World = GetWorld();
    if (!World)
    {
        return false;
    }

    // 忽略 Owner 自己（玩家胶囊体挡在相机前面，不忽略就永远只打到自己的胶囊）。
    FCollisionQueryParams QueryParams(TEXT("DigAim"), /*bTraceComplex=*/false, GetOwner());
    for (const TObjectPtr<AActor>& Ignored : ExtraIgnoredActors)
    {
        if (Ignored)
        {
            QueryParams.AddIgnoredActor(Ignored);
        }
    }

    return World->SweepSingleByChannel(
        OutHit,
        Start,
        End,
        FQuat::Identity,
        TraceChannel,
        FCollisionShape::MakeSphere(DigRadius),
        QueryParams);
}