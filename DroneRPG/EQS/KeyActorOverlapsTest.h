#pragma once
#include "CoreMinimal.h"
#include "EnvironmentQuery/EnvQueryTest.h"
#include "KeyActorOverlapsTest.generated.h"

UCLASS()
class DRONERPG_API UKeyActorOverlapsTest : public UEnvQueryTest
{
	GENERATED_BODY()

public:
	UKeyActorOverlapsTest(const FObjectInitializer& ObjectInitializer);
	virtual void RunTest(FEnvQueryInstance& QueryInstance) const override;

	UPROPERTY(EditDefaultsOnly, Category = Trace)
	TSubclassOf<UEnvQueryContext> Context;

	virtual FText GetDescriptionTitle() const override;
	virtual FText GetDescriptionDetails() const override;
};
