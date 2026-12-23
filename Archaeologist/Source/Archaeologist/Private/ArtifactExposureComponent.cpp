// Fill out your copyright notice in the Description page of Project Settings.

//文物的暴露判定函數
//Programmer: Jian Chun Hin, Ben
/*作用:判定文物是否暴露在空氣中，用于文物收取時的工具*/

/*
主要：該function僅適用於Actor Component 中的文物Actor

*/


#include "ArtifactExposureComponent.h"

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
	if (GetExposureRatio() >= ExposureThreshold && !IsCollected)
	{
		return true;
	}
	else
	{
		return false;
	}
}

void UArtifactExposureComponent::CalculateExposureRatio() const
{

}
