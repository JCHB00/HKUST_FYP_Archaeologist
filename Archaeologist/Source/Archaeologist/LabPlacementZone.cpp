#include "LabPlacementZone.h"
#include "Components/BoxComponent.h"
#include "ArtifactBase.h"
#include "ArtifactInventorySubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

ALabPlacementZone::ALabPlacementZone()
{
    PlacementVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("PlacementVolume"));
    RootComponent = PlacementVolume;
    PlacementVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    PlacementVolume->SetCollisionResponseToAllChannels(ECR_Overlap);
}

bool ALabPlacementZone::TryPlaceArtifact(int32 InventoryIndex, const FVector& PlaceLocation)
{
    UArtifactInventorySubsystem* Inv = GetGameInstance()->GetSubsystem<UArtifactInventorySubsystem>();
    if (!Inv) return false;

    // 1. 检查放置点是否在本区域内
    const FVector BoxCenter = PlacementVolume->GetComponentLocation();
    const FVector BoxExtent = PlacementVolume->GetScaledBoxExtent();

    if (!UKismetMathLibrary::IsPointInBox(PlaceLocation, BoxCenter, BoxExtent))
    {
        return false;
    }

    // 2. 从背包取出数据
    FArtifactData Data;
    if (!Inv->RemoveArtifact(InventoryIndex, Data)) return false;
    if (!Data.ArtifactClass) return false;

    // 3. 在指定位置 Spawn 文物 Actor
    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

    AArtifactBase* NewArtifact = GetWorld()->SpawnActor<AArtifactBase>(
        Data.ArtifactClass,
        PlaceLocation,
        FRotator::ZeroRotator,
        Params
    );

    if (NewArtifact)
    {
        NewArtifact->InitializeFromData(Data);
        return true;
    }

    // 如果 Spawn 失败，应该把数据还回背包（这里省略了回滚逻辑）
    return false;
}