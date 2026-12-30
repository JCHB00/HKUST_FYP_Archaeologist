// Fill out your copyright notice in the Description page of Project Settings.

// 文物的暴露判定函數
// Programmer: Jian Chun Hin, Ben
/* 作用:判定文物是否暴露在空氣中，用于文物收取時的工具 */

/*
主要：該 function 僅適用於 Actor Component 中的文物 Actor
*/

#include "ArtifactExposureComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "EngineUtils.h"
#include "../DigSite.h"

// Sets default values for this component's properties
UArtifactExposureComponent::UArtifactExposureComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}


// Called when the game starts
void UArtifactExposureComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
}


// Called every frame
void UArtifactExposureComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

float UArtifactExposureComponent::GetExposureRatio() const
{
	return ExposureRatio;
}

bool UArtifactExposureComponent::CanCollect() const
{
	// 未收集過，且不要求暴露或暴露比例已達標
	if (!IsCollected && (!Required_Exposure || GetExposureRatio() >= ExposureThreshold))
	{
		return true;
	}
	else
	{
		return false;
	}
}

void UArtifactExposureComponent::CalculateExposureRatio()
{
	// 使用 GetOwner 先找到當前掛靠的 Actor
	AActor* actor = GetOwner();
	if (actor == nullptr)
	{
		return;
	}

	// 找到文物 Actor 上的靜態網格元件
	UStaticMeshComponent* MeshComp = actor->FindComponentByClass<UStaticMeshComponent>();
	if (MeshComp == nullptr)
	{
		return;
	}

	UStaticMesh* Mesh = MeshComp->GetStaticMesh();
	if (Mesh == nullptr)
	{
		return;
	}

	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		return;
	}

	// Mesh 在本地空間的包圍盒
	const FBoxSphereBounds Bound = Mesh->GetBounds();
	const FVector BoxExtent = Bound.BoxExtent;
	const FVector Origin = Bound.Origin;

	// 六個面的法向量，以及每個面上的 u / v 方向
	static const FVector FaceNormals[6] =
	{
		FVector(1.0f,  0.0f,  0.0f), // +X
		FVector(-1.0f, 0.0f,  0.0f), // -X
		FVector(0.0f,  1.0f,  0.0f), // +Y
		FVector(0.0f,  -1.0f, 0.0f), // -Y
		FVector(0.0f,  0.0f,  1.0f), // +Z
		FVector(0.0f,  0.0f, -1.0f)  // -Z
	};

	static const FVector FaceTangentU[6] =
	{
		FVector(0.0f, 1.0f, 0.0f),
		FVector(0.0f, 1.0f, 0.0f),
		FVector(1.0f, 0.0f, 0.0f),
		FVector(1.0f, 0.0f, 0.0f),
		FVector(1.0f, 0.0f, 0.0f),
		FVector(1.0f, 0.0f, 0.0f)
	};

	static const FVector FaceTangentV[6] =
	{
		FVector(0.0f, 0.0f, 1.0f),
		FVector(0.0f, 0.0f, 1.0f),
		FVector(0.0f, 0.0f, 1.0f),
		FVector(0.0f, 0.0f, 1.0f),
		FVector(0.0f, 1.0f, 0.0f),
		FVector(0.0f, 1.0f, 0.0f)
	};

	if (SamplePerFace <= 0)
	{
		LastExposureRatio = 0.0f;
		ExposureRatio = 0.0f;
		return;
	}

	int32 AirCount = 0;
	int32 TotalCount = 0;
	const FTransform ComponentTransform = MeshComp->GetComponentTransform();

	// 逐個面、逐個採樣點進行計算
	for (int32 FaceIndex = 0; FaceIndex < 6; ++FaceIndex)
	{
		const FVector& FaceNormal = FaceNormals[FaceIndex];
		const FVector& TangentU = FaceTangentU[FaceIndex];
		const FVector& TangentV = FaceTangentV[FaceIndex];

		const float HalfNormal = FMath::Abs(FVector::DotProduct(FaceNormal, BoxExtent));
		const float HalfU = FMath::Abs(FVector::DotProduct(TangentU, BoxExtent));
		const float HalfV = FMath::Abs(FVector::DotProduct(TangentV, BoxExtent));

		const FVector FaceCenter = Origin + FaceNormal * HalfNormal;
		const FVector WorldNormal = ComponentTransform.TransformVectorNoScale(FaceNormal).GetSafeNormal();

		for (int32 i = 0; i < SamplePerFace; ++i)
		{
			for (int32 j = 0; j < SamplePerFace; ++j)
			{
				const float u = (static_cast<float>(i) + 0.5f) / static_cast<float>(SamplePerFace);
				const float v = (static_cast<float>(j) + 0.5f) / static_cast<float>(SamplePerFace);

				const FVector P_Local =
					FaceCenter
					+ TangentU * ((u * 2.0f - 1.0f) * HalfU)
					+ TangentV * ((v * 2.0f - 1.0f) * HalfV);

				// 本地採樣點轉世界座標，再沿面法向偏移指定距離
				const FVector W = ComponentTransform.TransformPosition(P_Local);
				const FVector Probe = W + WorldNormal * Offset;

				// 遍歷世界中的所有挖掘點，查詢該世界座標是否仍有土
				bool bHasSoil = false;
				for (TActorIterator<ADigSite> SiteIt(World); SiteIt; ++SiteIt)
				{
					if (SiteIt->IsSoilOccupiedAtWorldPoint(Probe))
					{
						bHasSoil = true;
						break;
					}
				}

				if (!bHasSoil)
				{
					++AirCount;
				}
				++TotalCount;
			}
		}
	}

	const float NewRatio = (TotalCount > 0)
		? static_cast<float>(AirCount) / static_cast<float>(TotalCount)
		: 0.0f;

	LastExposureRatio = NewRatio;
	ExposureRatio = NewRatio;
}
