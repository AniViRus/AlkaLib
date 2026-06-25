#include "AVRPReactiveOreExtractor.h"
#include "AVRPResourceNodeAlkali.h"
#include "FGInventoryComponent.h"
#include "Resources/FGResourceNode.h"
#include "FGFactoryConnectionComponent.h"

AAVRPReactiveOreExtractor::AAVRPReactiveOreExtractor() : Super()
{
    mInputInventory = CreateDefaultSubobject<UFGInventoryComponent>(TEXT("InputInventory"));
}

void AAVRPReactiveOreExtractor::BeginPlay()
{
    Super::BeginPlay();
    // Set up input inventory
    auto node = Cast<AAVRPResourceNodeAlkali>(GetExtractableResource().GetObject());
    if (!node) return;
    mCachedCatalystItemClass = node->mCatalystItemClass;
    mCachedOutputItemClass = node->mOutputItemClass;
    mItemsPerCycle = node->mItemsPerCycle;
    mCachedCatalystItemsPerCycle = node->mCatalystItemsPerCycle;
    mExtractCycleTime *= node->mCycleTime /* Cast<AAVRPReactiveOreExtractor>(GetClass()->GetDefaultObject())->mExtractCycleTime*/;
    GetInputInventory()->SetReplicationRelevancyOwner(this);
    GetInputInventory()->SetAllowedItemOnIndex(0, mCachedCatalystItemClass);
    GetOutputInventory()->SetAllowedItemOnIndex(0, mCachedOutputItemClass);
    GetOutputInventory()->RemoveArbitrarySlotSize(0);
    ForEachComponent<UFGFactoryConnectionComponent>(true, [&](UFGFactoryConnectionComponent* FactoryConn) {
        switch (FactoryConn->GetDirection()) {
        case EFactoryConnectionDirection::FCD_INPUT:
            mInputInventoryConnection = FactoryConn;
            mInputInventoryConnection->SetInventory(GetInputInventory());
            mInputInventoryConnection->SetInventoryAccessIndex(0);
            break;
        case EFactoryConnectionDirection::FCD_OUTPUT:
            mOutputInventoryConnection = FactoryConn;
            mOutputInventoryConnection->SetInventory(GetOutputInventory());
            mOutputInventoryConnection->SetInventoryAccessIndex(0);
            break;
        }
        });
}

bool AAVRPReactiveOreExtractor::CanProduce_Implementation() const
{
    // All the imaginable checks
    FInventoryStack Stack = FInventoryStack(mItemsPerCycle, mCachedOutputItemClass);
    return HasPower() && !IsProductionPaused() && mInputInventory->HasItems(mCachedCatalystItemClass, mCachedCatalystItemsPerCycle)
        && GetOutputInventory()->HasEnoughSpaceForStack(Stack);
}

void AAVRPReactiveOreExtractor::Factory_Tick(float dt)
{
    Super::Factory_Tick(dt);
    if (not HasAuthority() || IsProductionPaused()) {
        return;
    }

    //Grab Items into input inventory
    FInventoryItem item;
    float offset;
    while (mInputInventory->HasEnoughSpaceForItem(FInventoryItem(mCachedCatalystItemClass)) && mInputInventoryConnection->Factory_GrabOutput(item, offset, mCachedCatalystItemClass))
    {
        mInputInventory->AddItem(item);
    }
}

void AAVRPReactiveOreExtractor::Factory_TickProducing(float dt)
{
    //Not checking CanProduce(), it seems to be used outside of this method actually, maybe at Factory_Tick
    Super::Super::Factory_TickProducing(dt);
    if (not HasAuthority()) {
        return;
    }

    //Actual production
    mCurrentExtractProgress += (1.0f / CalcProductionCycleTimeForPotential(GetCurrentPotential())) * dt;
    if (mCurrentExtractProgress >= 1.0f)
    {
        mInputInventory->RemoveFromIndex(0, mCachedCatalystItemsPerCycle);
        FInventoryStack Stack = FInventoryStack(mItemsPerCycle, mCachedOutputItemClass);
        GetOutputInventory()->AddStackToIndex(0, Stack);
        Factory_ProductionCycleCompleted(mCurrentExtractProgress - 1.0f);
        mCurrentExtractProgress -= 1.0f;
    }
}
// UI helpers
float AAVRPReactiveOreExtractor::GetCatalystConsumptionPerMinute() const
{
    const float cycleTime = GetProductionCycleTime();
    if (cycleTime > SMALL_NUMBER)
    {
        return (mCachedCatalystItemsPerCycle / cycleTime) * 60;
    }
    return 0.0f;
}

float AAVRPReactiveOreExtractor::GetNumExtractedItemsPerMinute() const
{
    const float cycleTime = GetProductionCycleTime();
    if (cycleTime > SMALL_NUMBER)
    {
        return (mItemsPerCycle / cycleTime) * 60;
    }
    return 0.0f;
}



