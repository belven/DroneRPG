#include "KeyActorOverlapsTest.h"
#include "DroneRPG/LevelActors/KeyActor.h"
#include "DroneRPG/Utilities/FunctionLibrary.h"
#include "EnvironmentQuery/Items/EnvQueryItemType_VectorBase.h"

UKeyActorOverlapsTest::UKeyActorOverlapsTest(const FObjectInitializer& ObjectInitializer)
{
	// Set our ItemType to a vector, as the items (grid points) we're looking for, are locations in the world
	ValidItemType = UEnvQueryItemType_VectorBase::StaticClass();

	// Set Filter Type to range, this will then be a curve of values which allows us to have scores from 0 to 1. I need to look into this more to understand it better
	FilterType = EEnvTestFilterType::Range;

	// If we're filtering only, then we can only pass or fail locations, and scoring only just manipulates the current scores of items.
	// We want to do both, as we need to filter out of range and out of line of sight items but also score in range and in line of sight items higher, the closer they are to our current location
	TestPurpose = EEnvTestPurpose::Filter;

	// Scores that are higher considered better
	ScoringEquation = EEnvTestScoreEquation::Constant;
}

void UKeyActorOverlapsTest::RunTest(FEnvQueryInstance& QueryInstance) const
{
	// Query Owner will be the controller that ran the query
	auto* QueryOwner = QueryInstance.Owner.Get();

	TArray<FVector> ContextLocations;

	// This will get the locations created by our context, in our case it's a single location based on the AI Controllers GetLastKnowLocation
	if (!QueryInstance.PrepareContext(this->Context, ContextLocations))
	{
		return;
	}

	TArray<AKeyActor*> keyActors = mGetActorsInWorld<AKeyActor>(GetWorld());

	auto* distanceFound = QueryInstance.NamedParams.Find(TEXT("SpaceBetween"));

	if (distanceFound == nullptr)
	{
		return;
	}

	float distance = *distanceFound;

	for (FEnvQueryInstance::ItemIterator It(this, QueryInstance); It; ++It)
	{
		// Get the current item as a FVector
		FVector ItemLocation = GetItemLocation(QueryInstance, It.GetIndex());

		for (AKeyActor* keyActor : keyActors)
		{
			if (mIsWithinRange(ItemLocation, keyActor->GetActorLocation(), distance))
			{
				It.ForceItemState(EEnvItemStatus::Passed, 1);
			}
			else
			{
				It.ForceItemState(EEnvItemStatus::Failed, 0);
			}
		}
	}
}

FText UKeyActorOverlapsTest::GetDescriptionTitle() const
{
	return FText::FromString(FString::Printf(TEXT("Key Actor Overlaps Test")));
}

FText UKeyActorOverlapsTest::GetDescriptionDetails() const
{
	return Super::GetDescriptionDetails();
}
