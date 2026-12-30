#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "ArtifactData.h"
#include "ToolData.h"
#include "Engine/Texture2D.h"
#include "GameFramework/Actor.h"
#include "ArtifactInventorySubsystem.generated.h"

UENUM(BlueprintType)
enum class EInventoryItemCategory : uint8
{
    Tool,
    Artifact
};

USTRUCT(BlueprintType)
struct FInventoryEntry
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly)
    EInventoryItemCategory Category = EInventoryItemCategory::Artifact;

    UPROPERTY(BlueprintReadOnly)
    FName ItemID;

    UPROPERTY(BlueprintReadOnly)
    FText DisplayName;

    UPROPERTY(BlueprintReadOnly)
    UTexture2D* Icon = nullptr;

    UPROPERTY(BlueprintReadOnly)
    TSubclassOf<AActor> ActorClass = nullptr;

    // 各自陣列內的索引（UI 放下/移除時用）
    UPROPERTY(BlueprintReadOnly)
    int32 SourceIndex = INDEX_NONE;

    UPROPERTY(BlueprintReadOnly)
    FToolData ToolData;

    UPROPERTY(BlueprintReadOnly)
    FArtifactData ArtifactData;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnArtifactInventoryChanged);

UCLASS()
class ARCHAEOLOGIST_API UArtifactInventorySubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    // ===== 文物 API（保留原本用法）=====
    UFUNCTION(BlueprintCallable, Category = "Artifact Inventory")
    void AddArtifact(const FArtifactData& Data);

    UFUNCTION(BlueprintCallable, Category = "Artifact Inventory")
    bool RemoveArtifact(int32 Index, FArtifactData& OutData);

    UFUNCTION(BlueprintPure, Category = "Artifact Inventory")
    int32 GetArtifactCount() const { return StoredArtifacts.Num(); }

    UFUNCTION(BlueprintPure, Category = "Artifact Inventory")
    const TArray<FArtifactData>& GetAllArtifacts() const { return StoredArtifacts; }

    // ===== 工具 API =====
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    void AddToolEntry(const FToolData& Data);

    UFUNCTION(BlueprintPure, Category = "Inventory")
    int32 GetToolCount() const { return StoredTools.Num(); }

    UFUNCTION(BlueprintPure, Category = "Inventory")
    const TArray<FToolData>& GetAllTools() const { return StoredTools; }

    UFUNCTION(BlueprintCallable, Category = "Inventory")
    bool RemoveTool(int32 Index, FToolData& OutData);

    // ===== 統一背包 API =====
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    void AddArtifactEntry(const FArtifactData& Data);

    UFUNCTION(BlueprintPure, Category = "Inventory")
    TArray<FInventoryEntry> GetAllEntries() const;

    UPROPERTY(BlueprintAssignable, Category = "Inventory")
    FOnArtifactInventoryChanged OnInventoryChanged;

private:
    UPROPERTY()
    TArray<FArtifactData> StoredArtifacts;

    UPROPERTY()
    TArray<FToolData> StoredTools;
};