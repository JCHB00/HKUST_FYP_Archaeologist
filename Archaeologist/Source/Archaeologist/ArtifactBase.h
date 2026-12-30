#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ArtifactData.h"
#include "ArtifactBase.generated.h"

UCLASS(Blueprintable, BlueprintType)
class ARCHAEOLOGIST_API AArtifactBase : public AActor
{
    GENERATED_BODY()

public:
    AArtifactBase();

    UFUNCTION(BlueprintCallable, Category = "Artifact")
    void CollectToInventory();

    UFUNCTION(BlueprintCallable, Category = "Artifact")
    void InitializeFromData(const FArtifactData& InData);

    UFUNCTION(BlueprintPure, Category = "Artifact")
    FArtifactData GetArtifactData() const { 
        FArtifactData Result = ArtifactData;
        if (!Result.ArtifactClass)
        {
            Result.ArtifactClass = GetClass();
        }
        return Result;
    }

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    UStaticMeshComponent* ArtifactMesh;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Artifact")
    FArtifactData ArtifactData;
};