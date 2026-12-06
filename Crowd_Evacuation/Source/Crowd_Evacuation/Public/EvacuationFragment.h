#pragma once

#include "CoreMinimal.h"
#include "MassEntityTypes.h"
#include "EvacuationFragment.generated.h"

USTRUCT()
struct CROWD_EVACUATION_API FEvacuationFragment : public FMassFragment
{
    GENERATED_BODY()

    UPROPERTY()
    bool bEvacuationStarted = false;

    UPROPERTY()
    bool bEvacuated = false;

    UPROPERTY()
    FVector ExitLocation = FVector::ZeroVector;
};