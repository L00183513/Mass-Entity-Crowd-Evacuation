#pragma once

#include "CoreMinimal.h"
#include "MassEntityTraitBase.h"
#include "EvacTrait.generated.h"

UCLASS()
class CROWD_EVACUATION_API UEvacuationTrait : public UMassEntityTraitBase
{
    GENERATED_BODY()

public:

    virtual void BuildTemplate(FMassEntityTemplateBuildContext& BuildContext, const UWorld& World) const override;
};