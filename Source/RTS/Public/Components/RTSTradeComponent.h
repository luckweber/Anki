// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Buildings/RTSBuildingTypes.h"
#include "RTSTradeComponent.generated.h"

class URTSResourceComponent;
class URTSFactionComponent;

/**
 * FRTSTradeOffer
 * 
 * A trade offer (buy or sell).
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSTradeOffer
{
	GENERATED_BODY()

	FRTSTradeOffer()
		: ResourceType(ERTSResourceType::None)
		, Quantity(0)
		, PricePerUnit(1)
		, bIsBuyOffer(false)
	{
	}

	/** Resource being traded */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trade")
	ERTSResourceType ResourceType;

	/** Quantity available/wanted */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trade", meta = (ClampMin = "0"))
	int32 Quantity;

	/** Price per unit (in Cats) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trade", meta = (ClampMin = "1"))
	int32 PricePerUnit;

	/** Is this a buy offer (trader wants to buy) or sell offer (trader selling)? */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trade")
	bool bIsBuyOffer;

	int32 GetTotalPrice() const { return Quantity * PricePerUnit; }
};

/**
 * FRTSTradeTransaction
 * 
 * Record of a completed trade.
 */
USTRUCT(BlueprintType)
struct RTS_API FRTSTradeTransaction
{
	GENERATED_BODY()

	/** Resource traded */
	UPROPERTY(BlueprintReadOnly, Category = "Trade")
	ERTSResourceType ResourceType;

	/** Amount traded */
	UPROPERTY(BlueprintReadOnly, Category = "Trade")
	int32 Amount;

	/** Total price paid/received */
	UPROPERTY(BlueprintReadOnly, Category = "Trade")
	int32 TotalPrice;

	/** Was this a purchase (true) or sale (false)? */
	UPROPERTY(BlueprintReadOnly, Category = "Trade")
	bool bWasPurchase;

	/** Faction involved */
	UPROPERTY(BlueprintReadOnly, Category = "Trade")
	int32 OtherFactionID;

	/** Time of transaction */
	UPROPERTY(BlueprintReadOnly, Category = "Trade")
	float Timestamp;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTradeOffersChanged, const TArray<FRTSTradeOffer>&, Offers);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTradeCompleted, const FRTSTradeTransaction&, Transaction);

/**
 * URTSTradeComponent
 * 
 * Component that enables trading for an actor (trader NPC, shop building, etc).
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class RTS_API URTSTradeComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URTSTradeComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// ============================================
	// TRADING
	// ============================================

	/** Buy resources from this trader */
	UFUNCTION(BlueprintCallable, Category = "RTS|Trade")
	bool BuyFrom(AActor* Buyer, ERTSResourceType ResourceType, int32 Amount);

	/** Sell resources to this trader */
	UFUNCTION(BlueprintCallable, Category = "RTS|Trade")
	bool SellTo(AActor* Seller, ERTSResourceType ResourceType, int32 Amount);

	/** Get price for buying resources */
	UFUNCTION(BlueprintPure, Category = "RTS|Trade")
	int32 GetBuyPrice(ERTSResourceType ResourceType, int32 Amount) const;

	/** Get price for selling resources */
	UFUNCTION(BlueprintPure, Category = "RTS|Trade")
	int32 GetSellPrice(ERTSResourceType ResourceType, int32 Amount) const;

	/** Can buy this resource? */
	UFUNCTION(BlueprintPure, Category = "RTS|Trade")
	bool CanBuy(ERTSResourceType ResourceType, int32 Amount) const;

	/** Can sell this resource? */
	UFUNCTION(BlueprintPure, Category = "RTS|Trade")
	bool CanSell(ERTSResourceType ResourceType, int32 Amount) const;

	// ============================================
	// OFFERS
	// ============================================

	/** Get current sell offers (what trader is selling) */
	UFUNCTION(BlueprintPure, Category = "RTS|Trade")
	TArray<FRTSTradeOffer> GetSellOffers() const;

	/** Get current buy offers (what trader wants to buy) */
	UFUNCTION(BlueprintPure, Category = "RTS|Trade")
	TArray<FRTSTradeOffer> GetBuyOffers() const;

	/** Add a sell offer */
	UFUNCTION(BlueprintCallable, Category = "RTS|Trade")
	void AddSellOffer(ERTSResourceType ResourceType, int32 Quantity, int32 PricePerUnit);

	/** Add a buy offer */
	UFUNCTION(BlueprintCallable, Category = "RTS|Trade")
	void AddBuyOffer(ERTSResourceType ResourceType, int32 Quantity, int32 PricePerUnit);

	/** Remove an offer */
	UFUNCTION(BlueprintCallable, Category = "RTS|Trade")
	void RemoveOffer(ERTSResourceType ResourceType, bool bIsBuyOffer);

	/** Update offers based on inventory */
	UFUNCTION(BlueprintCallable, Category = "RTS|Trade")
	void RefreshOffers();

	// ============================================
	// RELATIONS
	// ============================================

	/** Can trade with another actor? */
	UFUNCTION(BlueprintPure, Category = "RTS|Trade")
	bool CanTradeWith(AActor* OtherActor) const;

	/** Get price modifier based on reputation */
	UFUNCTION(BlueprintPure, Category = "RTS|Trade")
	float GetReputationPriceModifier(AActor* OtherActor) const;

	// ============================================
	// TRANSACTION HISTORY
	// ============================================

	/** Get trade history */
	UFUNCTION(BlueprintPure, Category = "RTS|Trade")
	TArray<FRTSTradeTransaction> GetTradeHistory() const { return TradeHistory; }

	/** Clear trade history */
	UFUNCTION(BlueprintCallable, Category = "RTS|Trade")
	void ClearTradeHistory() { TradeHistory.Empty(); }

	// ============================================
	// EVENTS
	// ============================================

	UPROPERTY(BlueprintAssignable, Category = "RTS|Trade")
	FOnTradeOffersChanged OnTradeOffersChanged;

	UPROPERTY(BlueprintAssignable, Category = "RTS|Trade")
	FOnTradeCompleted OnTradeCompleted;

	// ============================================
	// CONFIGURATION
	// ============================================

	/** Base buy/sell offers */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Trade")
	TArray<FRTSTradeOffer> BaseOffers;

	/** Buy price markup (1.2 = 20% more expensive to buy) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Trade", meta = (ClampMin = "1.0", ClampMax = "3.0"))
	float BuyPriceMarkup = 1.2f;

	/** Sell price markdown (0.8 = 20% less when selling) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Trade", meta = (ClampMin = "0.1", ClampMax = "1.0"))
	float SellPriceMarkdown = 0.8f;

	/** How much reputation affects prices (-0.1 = 10% better per +100 rep) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Trade", meta = (ClampMin = "-0.5", ClampMax = "0"))
	float ReputationPriceScale = -0.1f;

	/** Max history entries to keep */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Trade", meta = (ClampMin = "0"))
	int32 MaxHistoryEntries = 100;

	/** Auto-restock interval (0 = no auto restock) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RTS|Trade", meta = (ClampMin = "0"))
	float RestockInterval = 300.0f;

protected:
	/** Get storage component */
	URTSResourceComponent* GetStorage() const;

	/** Get faction component */
	URTSFactionComponent* GetFaction() const;

	/** Record a transaction */
	void RecordTransaction(const FRTSTradeTransaction& Transaction);

	/** Restock inventory */
	void Restock();

private:
	/** Current offers */
	UPROPERTY()
	TArray<FRTSTradeOffer> CurrentOffers;

	/** Trade history */
	UPROPERTY()
	TArray<FRTSTradeTransaction> TradeHistory;

	/** Time until next restock */
	float TimeUntilRestock = 0.0f;
};

