#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "ArtifactData.generated.h"

class AArtifactBase;

USTRUCT(BlueprintType)
struct FArtifactData : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Artifact")
    FName ArtifactID;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Artifact")
    FText DisplayName;

    // ★ ArtifactClass 放在這裡
    UPROPERTY(EditAnywhere)
    TSubclassOf<AArtifactBase> ArtifactClass;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Artifact")
    UTexture2D* Icon;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Artifact")
    float Cleanliness = 0.f;
};