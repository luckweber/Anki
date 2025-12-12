// Copyright Epic Games, Inc. All Rights Reserved.

#include "Components/RTSTradeComponent.h"
#include "Components/RTSResourceComponent.h"
#include "Components/RTSFactionComponent.h"
#include "Factions/RTSFactionSubsystem.h"

URTSTradeComponent::URTSTradeComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void URTSTradeComponent::BeginPlay()
{
	Super::BeginPlay();

	// Initialize offers from base offers
	CurrentOffers = BaseOffers;
	TimeUntilRestock = RestockInterval;
}

void URTSTradeComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// Auto-restock
	if (RestockInterval > 0.0f)
	{
		TimeUntilRestock -= DeltaTime;
		if (TimeUntilRestock <= 0.0f)
		{
			Restock();
			TimeUntilRestock = RestockInterval;
		}
	}
}

// ============================================
// TRADING
// ============================================

bool URTSTradeComponent::BuyFrom(AActor* Buyer, ERTSResourceType ResourceType, int32 Amount)
{
	if (!Buyer || Amount <= 0)
	{
		return false;
	}

	// Check if can trade
	if (!CanTradeWith(Buyer))
	{
		UE_LOG(LogTemp, Warning, TEXT("Cannot trade with this actor"));
		return false;
	}

	// Check if we have the resource
	if (!CanBuy(ResourceType, Amount))
	{
		UE_LOG(LogTemp, Warning, TEXT("Trader doesn't have enough %s"), *UEnum::GetValueAsString(ResourceType));
		return false;
	}

	// Calculate price
	float PriceMod = GetReputationPriceModifier(Buyer);
	int32 TotalPrice = FMath::CeilToInt(GetBuyPrice(ResourceType, Amount) * PriceMod);

	// Get buyer's currency
	URTSResourceComponent* BuyerStorage = Buyer->FindComponentByClass<URTSResourceComponent>();
	if (!BuyerStorage || !BuyerStorage->HasResource(ERTSResourceType::Cats, TotalPrice))
	{
		UE_LOG(LogTemp, Warning, TEXT("Buyer doesn't have enough Cats"));
		return false;
	}

	// Get our storage
	URTSResourceComponent* OurStorage = GetStorage();
	if (!OurStorage)
	{
		return false;
	}

	// Execute trade
	BuyerStorage->RemoveResource(ERTSResourceType::Cats, TotalPrice);
	OurStorage->AddResource(ERTSResourceType::Cats, TotalPrice);

	int32 Transferred = OurStorage->RemoveResource(ResourceType, Amount);
	BuyerStorage->AddResource(ResourceType, Transferred);

	// Update offer quantities
	for (FRTSTradeOffer& Offer : CurrentOffers)
	{
		if (!Offer.bIsBuyOffer && Offer.ResourceType == ResourceType)
		{
			Offer.Quantity = FMath::Max(0, Offer.Quantity - Transferred);
		}
	}

	// Record transaction
	FRTSTradeTransaction Transaction;
	Transaction.ResourceType = ResourceType;
	Transaction.Amount = Transferred;
	Transaction.TotalPrice = TotalPrice;
	Transaction.bWasPurchase = true;
	Transaction.Timestamp = GetWorld()->GetTimeSeconds();
	
	URTSFactionComponent* BuyerFaction = Buyer->FindComponentByClass<URTSFactionComponent>();
	Transaction.OtherFactionID = BuyerFaction ? BuyerFaction->GetFactionID() : 0;
	
	RecordTransaction(Transaction);
	OnTradeCompleted.Broadcast(Transaction);

	UE_LOG(LogTemp, Log, TEXT("Sold %d %s for %d Cats"), Transferred, *UEnum::GetValueAsString(ResourceType), TotalPrice);
	return true;
}

bool URTSTradeComponent::SellTo(AActor* Seller, ERTSResourceType ResourceType, int32 Amount)
{
	if (!Seller || Amount <= 0)
	{
		return false;
	}

	if (!CanTradeWith(Seller))
	{
		return false;
	}

	if (!CanSell(ResourceType, Amount))
	{
		return false;
	}

	// Get seller's storage
	URTSResourceComponent* SellerStorage = Seller->FindComponentByClass<URTSResourceComponent>();
	if (!SellerStorage || !SellerStorage->HasResource(ResourceType, Amount))
	{
		return false;
	}

	// Calculate price
	float PriceMod = GetReputationPriceModifier(Seller);
	int32 TotalPrice = FMath::FloorToInt(GetSellPrice(ResourceType, Amount) * (2.0f - PriceMod)); // Better rep = more money

	// Check if we have enough Cats
	URTSResourceComponent* OurStorage = GetStorage();
	if (!OurStorage || !OurStorage->HasResource(ERTSResourceType::Cats, TotalPrice))
	{
		return false;
	}

	// Execute trade
	int32 Transferred = SellerStorage->RemoveResource(ResourceType, Amount);
	OurStorage->AddResource(ResourceType, Transferred);

	OurStorage->RemoveResource(ERTSResourceType::Cats, TotalPrice);
	SellerStorage->AddResource(ERTSResourceType::Cats, TotalPrice);

	// Update offer quantities
	for (FRTSTradeOffer& Offer : CurrentOffers)
	{
		if (Offer.bIsBuyOffer && Offer.ResourceType == ResourceType)
		{
			Offer.Quantity = FMath::Max(0, Offer.Quantity - Transferred);
		}
	}

	// Record transaction
	FRTSTradeTransaction Transaction;
	Transaction.ResourceType = ResourceType;
	Transaction.Amount = Transferred;
	Transaction.TotalPrice = TotalPrice;
	Transaction.bWasPurchase = false;
	Transaction.Timestamp = GetWorld()->GetTimeSeconds();
	
	URTSFactionComponent* SellerFaction = Seller->FindComponentByClass<URTSFactionComponent>();
	Transaction.OtherFactionID = SellerFaction ? SellerFaction->GetFactionID() : 0;
	
	RecordTransaction(Transaction);
	OnTradeCompleted.Broadcast(Transaction);

	UE_LOG(LogTemp, Log, TEXT("Bought %d %s for %d Cats"), Transferred, *UEnum::GetValueAsString(ResourceType), TotalPrice);
	return true;
}

int32 URTSTradeComponent::GetBuyPrice(ERTSResourceType ResourceType, int32 Amount) const
{
	for (const FRTSTradeOffer& Offer : CurrentOffers)
	{
		if (!Offer.bIsBuyOffer && Offer.ResourceType == ResourceType)
		{
			return Offer.PricePerUnit * Amount * BuyPriceMarkup;
		}
	}
	
	// Default price
	return Amount * 10 * BuyPriceMarkup;
}

int32 URTSTradeComponent::GetSellPrice(ERTSResourceType ResourceType, int32 Amount) const
{
	for (const FRTSTradeOffer& Offer : CurrentOffers)
	{
		if (Offer.bIsBuyOffer && Offer.ResourceType == ResourceType)
		{
			return Offer.PricePerUnit * Amount * SellPriceMarkdown;
		}
	}
	
	// Default price
	return Amount * 10 * SellPriceMarkdown;
}

bool URTSTradeComponent::CanBuy(ERTSResourceType ResourceType, int32 Amount) const
{
	URTSResourceComponent* Storage = GetStorage();
	if (!Storage)
	{
		return false;
	}

	// Check if we have the resource
	return Storage->HasResource(ResourceType, Amount);
}

bool URTSTradeComponent::CanSell(ERTSResourceType ResourceType, int32 Amount) const
{
	// Check if we're accepting this resource
	for (const FRTSTradeOffer& Offer : CurrentOffers)
	{
		if (Offer.bIsBuyOffer && Offer.ResourceType == ResourceType)
		{
			return Offer.Quantity >= Amount;
		}
	}
	return false;
}

// ============================================
// OFFERS
// ============================================

TArray<FRTSTradeOffer> URTSTradeComponent::GetSellOffers() const
{
	TArray<FRTSTradeOffer> Result;
	for (const FRTSTradeOffer& Offer : CurrentOffers)
	{
		if (!Offer.bIsBuyOffer && Offer.Quantity > 0)
		{
			Result.Add(Offer);
		}
	}
	return Result;
}

TArray<FRTSTradeOffer> URTSTradeComponent::GetBuyOffers() const
{
	TArray<FRTSTradeOffer> Result;
	for (const FRTSTradeOffer& Offer : CurrentOffers)
	{
		if (Offer.bIsBuyOffer && Offer.Quantity > 0)
		{
			Result.Add(Offer);
		}
	}
	return Result;
}

void URTSTradeComponent::AddSellOffer(ERTSResourceType ResourceType, int32 Quantity, int32 PricePerUnit)
{
	FRTSTradeOffer Offer;
	Offer.ResourceType = ResourceType;
	Offer.Quantity = Quantity;
	Offer.PricePerUnit = PricePerUnit;
	Offer.bIsBuyOffer = false;
	CurrentOffers.Add(Offer);
	OnTradeOffersChanged.Broadcast(CurrentOffers);
}

void URTSTradeComponent::AddBuyOffer(ERTSResourceType ResourceType, int32 Quantity, int32 PricePerUnit)
{
	FRTSTradeOffer Offer;
	Offer.ResourceType = ResourceType;
	Offer.Quantity = Quantity;
	Offer.PricePerUnit = PricePerUnit;
	Offer.bIsBuyOffer = true;
	CurrentOffers.Add(Offer);
	OnTradeOffersChanged.Broadcast(CurrentOffers);
}

void URTSTradeComponent::RemoveOffer(ERTSResourceType ResourceType, bool bIsBuyOffer)
{
	CurrentOffers.RemoveAll([ResourceType, bIsBuyOffer](const FRTSTradeOffer& Offer) {
		return Offer.ResourceType == ResourceType && Offer.bIsBuyOffer == bIsBuyOffer;
	});
	OnTradeOffersChanged.Broadcast(CurrentOffers);
}

void URTSTradeComponent::RefreshOffers()
{
	URTSResourceComponent* Storage = GetStorage();
	if (!Storage)
	{
		return;
	}

	// Update sell offers based on actual inventory
	for (FRTSTradeOffer& Offer : CurrentOffers)
	{
		if (!Offer.bIsBuyOffer)
		{
			Offer.Quantity = Storage->GetResourceAmount(Offer.ResourceType);
		}
	}

	OnTradeOffersChanged.Broadcast(CurrentOffers);
}

// ============================================
// RELATIONS
// ============================================

bool URTSTradeComponent::CanTradeWith(AActor* OtherActor) const
{
	if (!OtherActor)
	{
		return false;
	}

	// Get factions
	URTSFactionComponent* OurFaction = GetFaction();
	URTSFactionComponent* TheirFaction = OtherActor->FindComponentByClass<URTSFactionComponent>();

	if (!OurFaction || !TheirFaction)
	{
		return true; // If no faction system, allow trade
	}

	// Check if hostile
	if (OurFaction->IsHostileTo(OtherActor))
	{
		return false;
	}

	// Check faction trade capability
	URTSFactionSubsystem* FactionSub = URTSFactionSubsystem::GetFactionSubsystem(GetOwner());
	if (FactionSub)
	{
		FRTSFactionInfo OurInfo = FactionSub->GetFactionInfo(OurFaction->GetFactionID());
		if (!OurInfo.bCanTrade)
		{
			return false;
		}
	}

	return true;
}

float URTSTradeComponent::GetReputationPriceModifier(AActor* OtherActor) const
{
	URTSFactionComponent* OurFaction = GetFaction();
	URTSFactionComponent* TheirFaction = OtherActor ? OtherActor->FindComponentByClass<URTSFactionComponent>() : nullptr;

	if (!OurFaction || !TheirFaction)
	{
		return 1.0f;
	}

	// Get reputation
	URTSFactionSubsystem* FactionSub = URTSFactionSubsystem::GetFactionSubsystem(GetOwner());
	if (!FactionSub)
	{
		return 1.0f;
	}

	int32 Reputation = FactionSub->GetReputation(TheirFaction->GetFactionID(), OurFaction->GetFactionID());
	
	// Convert reputation (-100 to 100) to price modifier
	// At 0 rep: 1.0 modifier
	// At +100 rep: 0.9 modifier (10% discount) with default scale
	// At -100 rep: 1.1 modifier (10% markup) with default scale
	float Modifier = 1.0f + (Reputation / 100.0f) * ReputationPriceScale;
	
	return FMath::Clamp(Modifier, 0.5f, 2.0f);
}

// ============================================
// INTERNAL
// ============================================

URTSResourceComponent* URTSTradeComponent::GetStorage() const
{
	return GetOwner()->FindComponentByClass<URTSResourceComponent>();
}

URTSFactionComponent* URTSTradeComponent::GetFaction() const
{
	return GetOwner()->FindComponentByClass<URTSFactionComponent>();
}

void URTSTradeComponent::RecordTransaction(const FRTSTradeTransaction& Transaction)
{
	TradeHistory.Add(Transaction);
	
	// Limit history size
	while (TradeHistory.Num() > MaxHistoryEntries)
	{
		TradeHistory.RemoveAt(0);
	}
}

void URTSTradeComponent::Restock()
{
	// Reset offers to base
	CurrentOffers = BaseOffers;

	// Add resources to storage
	URTSResourceComponent* Storage = GetStorage();
	if (Storage)
	{
		for (const FRTSTradeOffer& Offer : BaseOffers)
		{
			if (!Offer.bIsBuyOffer)
			{
				// Restock sell offers
				int32 Current = Storage->GetResourceAmount(Offer.ResourceType);
				if (Current < Offer.Quantity)
				{
					Storage->AddResource(Offer.ResourceType, Offer.Quantity - Current);
				}
			}
		}
	}

	OnTradeOffersChanged.Broadcast(CurrentOffers);
	UE_LOG(LogTemp, Log, TEXT("Trader restocked"));
}

