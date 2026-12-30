#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LabPlacementZone.generated.h"

class UBoxComponent;
class AArtifactBase;

UCLASS()
class ARCHAEOLOGIST_API ALabPlacementZone : public AActor
{
    GENERATED_BODY()

public:
    ALabPlacementZone();

    // 由玩家的交互输入调用
    UFUNCTION(BlueprintCallable, Category = "Lab")
    bool TryPlaceArtifact(int32 InventoryIndex, const FVector& PlaceLocation);

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    UBoxComponent* PlacementVolume;

    // 用于 Spawn 时的碰撞查询，避免文物卡进墙里
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float SpawnRadius = 50.f;
};