#include "ArtifactInventorySubsystem.h"
#include "ToolBase.h"
#include "ArtifactBase.h"

void UArtifactInventorySubsystem::AddArtifact(const FArtifactData& Data)
{
    StoredArtifacts.Add(Data);
    OnInventoryChanged.Broadcast();
}

bool UArtifactInventorySubsystem::RemoveArtifact(int32 Index, FArtifactData& OutData)
{
    if (!StoredArtifacts.IsValidIndex(Index)) return false;

    OutData = StoredArtifacts[Index];
    StoredArtifacts.RemoveAt(Index);
    OnInventoryChanged.Broadcast();
    return true;
}

void UArtifactInventorySubsystem::AddArtifactEntry(const FArtifactData& Data)
{
    AddArtifact(Data);
}

void UArtifactInventorySubsystem::AddToolEntry(const FToolData& Data)
{
    StoredTools.Add(Data);
    OnInventoryChanged.Broadcast();
}

bool UArtifactInventorySubsystem::RemoveTool(int32 Index, FToolData& OutData)
{
    if (!StoredTools.IsValidIndex(Index)) return false;

    OutData = StoredTools[Index];
    StoredTools.RemoveAt(Index);
    OnInventoryChanged.Broadcast();
    return true;
}

TArray<FInventoryEntry> UArtifactInventorySubsystem::GetAllEntries() const
{
    TArray<FInventoryEntry> Result;

    // 工具
    for (int32 i = 0; i < StoredTools.Num(); ++i)
    {
        const FToolData& Tool = StoredTools[i];

        FInventoryEntry Entry;
        Entry.Category = EInventoryItemCategory::Tool;
        Entry.ItemID = Tool.ToolID;
        Entry.DisplayName = Tool.ToolName;
        Entry.Icon = Tool.ToolIcon;
        Entry.ActorClass = Tool.ToolClass;
        Entry.SourceIndex = i;
        Entry.ToolData = Tool;

        Result.Add(Entry);
    }

    // 文物
    for (int32 i = 0; i < StoredArtifacts.Num(); ++i)
    {
        const FArtifactData& Artifact = StoredArtifacts[i];

        FInventoryEntry Entry;
        Entry.Category = EInventoryItemCategory::Artifact;
        Entry.ItemID = Artifact.ArtifactID;
        Entry.DisplayName = Artifact.DisplayName;
        Entry.Icon = Artifact.Icon;
        Entry.ActorClass = Artifact.ArtifactClass;
        Entry.SourceIndex = i;
        Entry.ArtifactData = Artifact;

        Result.Add(Entry);
    }

    return Result;
}