#include "World/CollectiblesSubsystem.h"

void UCollectiblesSubsystem::AddCoins(int32 Amount)
{
	Coins += Amount;
	OnChanged.Broadcast();
}

void UCollectiblesSubsystem::AddPage()
{
	++Pages;
	OnChanged.Broadcast();
}

bool UCollectiblesSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}
