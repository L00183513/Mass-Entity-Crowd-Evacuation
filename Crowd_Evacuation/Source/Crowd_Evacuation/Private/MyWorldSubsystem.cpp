#
#include "MyWorldSubsystem.h"
#include "Engine/World.h"
#include "EngineUtils.h"

void UMyWorldSubsystem::StartEvacuation()
{
    bEvacuationStarted = false;
    EvacuatedCount = 0;
    bPopulationCountInitialised = false;
    bExitLocationFound = false;

    // Find the exit on the game thread
    UWorld* World = GetWorld();

    if (!World)
    {
        return;
    }

    for (TActorIterator<AActor> It(World); It; ++It)
    {
        if (It->Tags.Contains(FName(TEXT("Exit"))))
        {
            ExitLocation = It->GetActorLocation();
            bExitLocationFound = true;
            break;
        }
    }

    if (!bExitLocationFound)
    {
        UE_LOG(LogTemp, Warning, TEXT("Exit actor not found!"));
        return;
    }

    bEvacuationStarted = true;

    UE_LOG(LogTemp, Warning, TEXT("EVACUATION STARTED"));
    UE_LOG(LogTemp, Warning, TEXT("Exit Location: %s"),
        *ExitLocation.ToString());
}

void UMyWorldSubsystem::RegisterEvacuatedAgent()
{
    EvacuatedCount++;

    UE_LOG(LogTemp, Warning, TEXT("Evacuated: %d / %d"),
        EvacuatedCount, TotalAgentCount);
}
