
#pragma once

#include "CoreMinimal.h"
#include "MassStateTreeTypes.h"
#include "MassStateTreeExecutionContext.h"
#include "MassStateTreeDependency.h"
#include "EvacuationFragment.h"
#include "EvacuationStartedCondition.generated.h"

USTRUCT()
struct FEvacuationStartedConditionInstanceData
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, Category = "Condition")
    bool bInvert = false;
};

USTRUCT(meta = (DisplayName = "Evacuation Started"))
struct CROWD_EVACUATION_API FEvacuationStartedCondition : public FMassStateTreeConditionBase
{
    GENERATED_BODY()

    using FInstanceDataType = FEvacuationStartedConditionInstanceData;

    virtual const UStruct* GetInstanceDataType() const override
    {
        return FInstanceDataType::StaticStruct();
    }

    virtual bool TestCondition(FStateTreeExecutionContext& Context) const override;

    virtual void GetDependencies(UE::MassBehavior::FStateTreeDependencyBuilder& Builder) const override;
};
