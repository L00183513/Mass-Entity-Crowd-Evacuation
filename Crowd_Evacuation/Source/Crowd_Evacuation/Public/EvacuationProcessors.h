#pragma once

#include "CoreMinimal.h"
#include "MassProcessor.h"
#include "MassEntityQuery.h"
#include "EvacuationProcessors.generated.h"

UCLASS()
class CROWD_EVACUATION_API UEvacuationProcessor : public UMassProcessor
{
    GENERATED_BODY()

public:
    UEvacuationProcessor();

protected:

    virtual void ConfigureQueries(const TSharedRef<FMassEntityManager>& EntityManager) override;

    virtual void Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context) override;

private:

    FMassEntityQuery EntityQuery;
};