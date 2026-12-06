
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
    UFUNCTION(BlueprintCallable, Category = "Evacuation")
    void StartEvacuation();
};
