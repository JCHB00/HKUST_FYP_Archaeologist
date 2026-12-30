#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ToolData.h"
#include "ToolBase.generated.h"

UCLASS(Blueprintable, BlueprintType)
class ARCHAEOLOGIST_API AToolBase : public AActor
{
    GENERATED_BODY()

public:
    AToolBase();

    virtual void BeginPlay() override;

    UFUNCTION(BlueprintCallable, Category = "Tool")
    virtual void OnEquip();

    UFUNCTION(BlueprintCallable, Category = "Tool")
    virtual void OnUnequip();

    UFUNCTION(BlueprintImplementableEvent, Category = "Tool")
    void UseTool();

    UFUNCTION(BlueprintCallable, Category = "Tool")
    void InitializeFromToolData(const FToolData& InData);

    UFUNCTION(BlueprintPure, Category = "Tool")
    FToolData GetToolData() const { 
        FToolData Result = ToolData;
        if (!Result.ToolClass)
        {
            Result.ToolClass = GetClass(); // 自動補成 BP_Trowels
        }
        return Result;
    }

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    class UStaticMeshComponent* ToolMesh;

    // 直接指定 DT_Tools 的哪一列
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tool")
    FDataTableRowHandle ToolDataRow;

    // 可留空；BeginPlay 會從 ToolDataRow 自動補
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tool")
    FToolData ToolData;
};
