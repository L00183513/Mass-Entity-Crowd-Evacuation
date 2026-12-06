#include "EvacTrait.h"
#include "EvacuationFragment.h"
#include "MassEntityTemplateRegistry.h"
#include "MassNavigationFragments.h"

void UEvacuationTrait::BuildTemplate(FMassEntityTemplateBuildContext& BuildContext, const UWorld& World) const
{
    BuildContext.AddFragment<FEvacuationFragment>();

}