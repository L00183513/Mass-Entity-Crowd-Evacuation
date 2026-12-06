
#include "EvacuationStartedCondition.h"
#include "StateTreeExecutionContext.h"

bool FEvacuationStartedCondition::TestCondition(FStateTreeExecutionContext& Context) const
{
    // Get this condition's instance data
    const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);

    // Get the Mass Entity running this State Tree
    const FMassStateTreeExecutionContext& MassContext =
        static_cast<const FMassStateTreeExecutionContext&>(Context);

    const FMassEntityHandle Entity = MassContext.GetEntity();

    // Read that entity's evacuation fragment
    const FEvacuationFragment& Fragment =
        MassContext.GetEntityManager().GetFragmentDataChecked<FEvacuationFragment>(Entity);

    // Check whether evacuation has started
    return InstanceData.bInvert
        ? !Fragment.bEvacuationStarted
        : Fragment.bEvacuationStarted;
}

void FEvacuationStartedCondition::GetDependencies(
    UE::MassBehavior::FStateTreeDependencyBuilder& Builder) const
{
    Builder.AddReadOnly<FEvacuationFragment>();
}
