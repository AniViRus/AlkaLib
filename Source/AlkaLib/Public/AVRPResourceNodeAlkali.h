#pragma once

#include "CoreMinimal.h"
#include "Resources/FGResourceNode.h"
#include "AVRPResourceNodeAlkali.generated.h"

/**
 * 
 */
UCLASS()
class ALKALIB_API AAVRPResourceNodeAlkali : public AFGResourceNode
{
	GENERATED_BODY()
public:
	//Item to be consumed
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Resource")
	TSubclassOf<class UFGItemDescriptor> mCatalystItemClass;
	//Item to be produced
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Resource")
	TSubclassOf<class UFGItemDescriptor> mOutputItemClass;
	//Cycle time (for Mk.1 extractor, normal node quality)
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Resource", meta = (ClampMin = "1"))
	float mCycleTime;
	//Consumption of catalyst item per cycle
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Resource", meta = (ClampMin = "1"))
	int32 mCatalystItemsPerCycle;
	//Production of output item per cycle
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Resource", meta = (ClampMin = "1"))
	int32 mItemsPerCycle;
};
