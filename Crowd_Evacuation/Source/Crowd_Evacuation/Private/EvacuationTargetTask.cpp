// Fill out your copyright notice in the Description page of Project Settings.


#include "EvacuationTargetTask.h"
#include "MassStateTreeExecutionContext.h"

EStateTreeRunStatus FEvacuationTargetTask::EnterState(
    FStateTreeExecutionContext& Context,
    const FStateTreeTransitionResult& Transition) const
{
    FMassStateTreeExecutionContext& MassContext =
        static_cast<FMassStateTreeExecutionContext&>(Context);

    const FMassEntityHandle Entity = MassContext.GetEntity();

    const FEvacuationFragment& Evacuation =
        MassContext.GetEntityManager()
        .GetFragmentDataChecked<FEvacuationFragment>(Entity);

    FEvacuationTargetTaskInstanceData& InstanceData =
        Context.GetInstanceData(*this);

    InstanceData.TargetLocation.EndOfPathPosition =
        TOptional<FVector>(Evacuation.ExitLocation);

    InstanceData.TargetLocation.EndOfPathIntent =
        EMassMovementAction::Stand;

    return EStateTreeRunStatus::Running;
}

void FEvacuationTargetTask::GetDependencies(
    UE::MassBehavior::FStateTreeDependencyBuilder& Builder) const
{
    Builder.AddReadOnly<FEvacuationFragment>();
}
