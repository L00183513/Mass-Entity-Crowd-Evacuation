#include "EvacuationProcessors.h"
#include "EvacuationFragment.h"
#include "MyWorldSubsystem.h"
#include "Engine/World.h"
#include "MassExecutionContext.h"

UEvacuationProcessor::UEvacuationProcessor()
    : EntityQuery(*this)
{
    bAutoRegisterWithProcessingPhases = true;
}

void UEvacuationProcessor::ConfigureQueries(const TSharedRef<FMassEntityManager>& EntityManager)
{
    EntityQuery.AddRequirement<FEvacuationFragment>(
        EMassFragmentAccess::ReadWrite);
}

void UEvacuationProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context)
{
    UE_LOG(LogTemp, Warning, TEXT("EVACUATION PROCESSOR RUNNING"));
    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    UMyWorldSubsystem* Subsystem = World->GetSubsystem<UMyWorldSubsystem>();
    if (!Subsystem)
    {
        return;
    }

    const bool bStarted = Subsystem->bEvacuationStarted;
    UE_LOG(LogTemp, Warning, TEXT("Evacuation Started: %s"), bStarted ? TEXT("TRUE") : TEXT("FALSE"));

    EntityQuery.ForEachEntityChunk(EntityManager, Context,
        [bStarted](FMassExecutionContext& Context)
        {
            auto Fragments = Context.GetMutableFragmentView<FEvacuationFragment>();

            for (FEvacuationFragment& Fragment : Fragments)
            {
                Fragment.bEvacuationStarted = bStarted;
                UE_LOG(LogTemp, Warning, TEXT("Agent Fragment Evacuation: %s"), Fragment.bEvacuationStarted ? TEXT("TRUE") : TEXT("FALSE"));
            }
        });
}
