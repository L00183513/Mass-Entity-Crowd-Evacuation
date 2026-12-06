
#include "EvacuationProcessors.h"
#include "EvacuationFragment.h"
#include "MyWorldSubsystem.h"
#include "Engine/World.h"
#include "MassExecutionContext.h"
#include "MassNavigationFragments.h"
#include "Mass/EntityFragments.h"

UEvacuationProcessor::UEvacuationProcessor()
    : EntityQuery(*this)
{
    bAutoRegisterWithProcessingPhases = true;
}

void UEvacuationProcessor::ConfigureQueries(const TSharedRef<FMassEntityManager>& EntityManager)
{
    EntityQuery.AddRequirement<FEvacuationFragment>(
        EMassFragmentAccess::ReadWrite);

    EntityQuery.AddRequirement<FMassMoveTargetFragment>(
        EMassFragmentAccess::ReadWrite);

    EntityQuery.AddRequirement<FTransformFragment>(
        EMassFragmentAccess::ReadOnly);
}

void UEvacuationProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context)
{
    UWorld* World = GetWorld();

    if (!World)
    {
        return;
    }

    UMyWorldSubsystem* Subsystem = World->GetSubsystem<UMyWorldSubsystem>();

    if (!Subsystem || !Subsystem->bEvacuationStarted ||
        !Subsystem->bExitLocationFound)
    {
        return;
    }

    const FVector ExitLocation = Subsystem->ExitLocation;

    // Initialise the population count
    if (!Subsystem->bPopulationCountInitialised)
    {
        int32 AgentCount = 0;

        EntityQuery.ForEachEntityChunk(EntityManager, Context,
            [&AgentCount](FMassExecutionContext& ChunkContext)
            {
                AgentCount += ChunkContext.GetNumEntities();
            });

        Subsystem->TotalAgentCount = AgentCount;
        Subsystem->EvacuatedCount = 0;
        Subsystem->bPopulationCountInitialised = true;

        UE_LOG(LogTemp, Warning, TEXT("Total Agents: %d"),
            Subsystem->TotalAgentCount);
    }

    // Process agents
    EntityQuery.ForEachEntityChunk(EntityManager, Context,
        [ExitLocation, World, Subsystem](FMassExecutionContext& Context)
        {
            auto EvacuationFragments =
                Context.GetMutableFragmentView<FEvacuationFragment>();

            auto MoveTargets =
                Context.GetMutableFragmentView<FMassMoveTargetFragment>();

            const auto Transforms =
                Context.GetFragmentView<FTransformFragment>();

            for (int32 i = 0; i < Context.GetNumEntities(); i++)
            {
                FEvacuationFragment& Evacuation = EvacuationFragments[i];

                FMassMoveTargetFragment& MoveTarget = MoveTargets[i];

                const FVector AgentLocation =
                    Transforms[i].GetTransform().GetLocation();

                // Give the agent its evacuation destination
                if (!Evacuation.bEvacuationStarted)
                {
                    MoveTarget.CreateNewAction(
                        EMassMovementAction::Move, *World);

                    MoveTarget.Center = ExitLocation;
                    MoveTarget.DesiredSpeed.Set(300.0f);
                    MoveTarget.SlackRadius = 100.0f;
                    MoveTarget.IntentAtGoal = EMassMovementAction::Stand;

                    const FVector Direction = ExitLocation - AgentLocation;

                    MoveTarget.DistanceToGoal = Direction.Size2D();
                    MoveTarget.Forward = Direction.GetSafeNormal2D();

                    Evacuation.ExitLocation = ExitLocation;
                    Evacuation.bEvacuationStarted = true;
                }

                // Check whether the agent reached the exit
                const float DistanceSquared =
                    FVector::DistSquared2D(AgentLocation, ExitLocation);

                if (!Evacuation.bEvacuated &&
                    DistanceSquared <= FMath::Square(150.0f))
                {
                    Evacuation.bEvacuated = true;

                    Subsystem->RegisterEvacuatedAgent();

                    Context.Defer().DestroyEntity(Context.GetEntity(i));
                }
            }
        });
}
