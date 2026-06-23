#pragma once

#include "CoreMinimal.h"
#include "Buildables/FGBuildableResourceExtractor.h"
#include "AVRPReactiveOreExtractor.generated.h"

/**
 * 
 */
UCLASS()
class ALKALIB_API AAVRPReactiveOreExtractor : public AFGBuildableResourceExtractor
{
	GENERATED_BODY()
public:
    AAVRPReactiveOreExtractor();

    // Begin AActor interface
    virtual void BeginPlay() override;
    // End AActor interface

    //~ Begin FGBuildableFactory Interface
    virtual bool CanProduce_Implementation() const override;
    virtual void Factory_Tick(float dt) override;
    virtual void Factory_TickProducing(float dt) override;
    //~ End FGBuildableFactory Interface

    /** Get the input inventory where catalyst items are stored */
    UFUNCTION(BlueprintPure, Category = "Factory")
    class UFGInventoryComponent* GetInputInventory() const { return mInputInventory; }

    /** Get the catalyst consumption rate per minute converted for displaying in the UI*/
    UFUNCTION(BlueprintPure, Category = "Extraction")
    float GetCatalystConsumptionPerMinute() const;

    /** Get the quantity of items extracted per minute converted for displaying in the UI */
    UFUNCTION(BlueprintPure, Category = "Extraction")
    float GetNumExtractedItemsPerMinute() const;

public:
    UPROPERTY(BlueprintReadOnly)
    TObjectPtr<class UFGInventoryComponent> mInputInventory;

    UPROPERTY(BlueprintReadOnly)
    TObjectPtr<class UFGFactoryConnectionComponent> mInputInventoryConnection;

    UPROPERTY(BlueprintReadOnly)
    TObjectPtr<class UFGFactoryConnectionComponent> mOutputInventoryConnection;

    UPROPERTY(BlueprintReadOnly)
    TSubclassOf<class UFGItemDescriptor> mCachedOutputItemClass;

    UPROPERTY(BlueprintReadOnly)
    TSubclassOf<class UFGItemDescriptor> mCachedCatalystItemClass;
    UPROPERTY(BlueprintReadOnly)
    float mCachedCatalystItemsPerCycle;
};
