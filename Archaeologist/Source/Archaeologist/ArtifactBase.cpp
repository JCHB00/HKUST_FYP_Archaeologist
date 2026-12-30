#include "ArtifactBase.h"
#include "Components/StaticMeshComponent.h"
#include "ArtifactInventorySubsystem.h" // 加「收起」交互

AArtifactBase::AArtifactBase()
{
    PrimaryActorTick.bCanEverTick = false;

    ArtifactMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ArtifactMesh"));
    RootComponent = ArtifactMesh;

    ArtifactMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    ArtifactMesh->SetCollisionResponseToAllChannels(ECR_Block);
    ArtifactMesh->SetSimulatePhysics(false);
}

void AArtifactBase::CollectToInventory()
{
    ArtifactData.ArtifactClass = GetClass(); // eg 自動補成 BP_Bowl

    if (UArtifactInventorySubsystem* Inv =
        GetGameInstance()->GetSubsystem<UArtifactInventorySubsystem>())
    {
        Inv->AddArtifact(ArtifactData);
    }
    Destroy();
}

void AArtifactBase::InitializeFromData(const FArtifactData& InData)
{
    ArtifactData = InData;
    // 如果 ArtifactClass 对应的蓝图类已经在 Class Defaults 里设置好了 Mesh，
    // 这里可以不用额外处理；如果需要动态换 Mesh，可以从 DataTable 里再取。
}
