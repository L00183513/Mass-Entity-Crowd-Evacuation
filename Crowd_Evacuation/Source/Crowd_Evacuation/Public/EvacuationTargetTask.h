
#pragma once

#include "CoreMinimal.h"
#include "MassStateTreeTypes.h"
#include "MassStateTreeExecutionContext.h"
#include "MassStateTreeDependency.h"
#include "MassNavigationTypes.h"
#include "EvacuationFragment.h"
#include "EvacuationTargetTask.generated.h"

USTRUCT()
struct FEvacuationTargetTaskInstanceData
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, Category = "Output")
    FMassTargetLocation TargetLocation;
};

USTRUCT(meta = (DisplayName = "Get Evacuation Target"))
struct CROWD_EVACUATION_API FEvacuationTargetTask
    : public FMassStateTreeTaskBase
{
    GENERATED_BODY()

    using FInstanceDataType = FEvacuationTargetTaskInstanceData;

    virtual const UStruct* GetInstanceDataType() const override
    {
        return FInstanceDataType::StaticStruct();
    }

    virtual EStateTreeRunStatus EnterState(
        FStateTreeExecutionContext& Context,
        const FStateTreeTransitionResult& Transition
    ) const override;

    virtual void GetDependencies(
        UE::MassBehavior::FStateTreeDependencyBuilder& Builder
    ) const override;
};
