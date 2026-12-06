
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "MyWorldSubsystem.generated.h"

UCLASS()
class CROWD_EVACUATION_API UMyWorldSubsystem : public UWorldSubsystem
{
    GENERATED_BODY()

public:

    UPROPERTY(BlueprintReadWrite, Category = "Evacuation")
    bool bEvacuationStarted = false;

    UPROPERTY(BlueprintReadWrite, Category = "Evacuation")
    int32 EvacuatedCount = 0;

    UPROPERTY(BlueprintReadWrite, Category = "Evacuation")
    int32 TotalAgentCount = 0;

    UPROPERTY(BlueprintReadWrite, Category = "Evacuation")
    bool bPopulationCountInitialised = false;

    UPROPERTY(BlueprintReadWrite, Category = "Evacuation")
    FVector ExitLocation = FVector::ZeroVector;

    UPROPERTY(BlueprintReadWrite, Category = "Evacuation")
    bool bExitLocationFound = false;

    UFUNCTION(BlueprintCallable, Category = "Evacuation")
    void StartEvacuation();

    UFUNCTION(BlueprintCallable, Category = "Evacuation")
    void RegisterEvacuatedAgent();
};
