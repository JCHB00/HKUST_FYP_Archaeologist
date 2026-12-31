// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ArtifactExposureComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ARCHAEOLOGIST_API UArtifactExposureComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UArtifactExposureComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// 在 UE 编辑器和蓝图中使用
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Exposure")
	float ExposureThreshold = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Exposure")
	int32 SamplePerFace = 5;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Exposure")
	float Offset = 2.0f;

	// false = 不要求暴露比例，可以直接收取；true = 必须达到 ExposureThreshold
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Exposure")
	bool Required_Exposure = true;//默認true:每一個actor都需要進行暴露判定

	UPROPERTY(BlueprintReadWrite, Category = "Exposure")
	bool IsCollected = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Exposure")
	float LastExposureRatio = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Exposure")
	float ExposureRatio = 0.0f;

	UFUNCTION(BlueprintPure, Category = "Exposure")
	float GetExposureRatio() const;

	UFUNCTION(BlueprintPure, Category = "Exposure")
	bool CanCollect() const;

	UFUNCTION(BlueprintCallable, Category = "Exposure")
	void CalculateExposureRatio();
};
