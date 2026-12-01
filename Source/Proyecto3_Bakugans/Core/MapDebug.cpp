#include "Core/MapDebug.h"

#include "HAL/IConsoleManager.h"

void AMapDebug::BeginPlay()
{
	Super::BeginPlay();

	// Set as if typed in the console, so it can still be turned off by hand while playing
	for (const FString& Switch : Switches)
	{
		if (IConsoleVariable* Variable = IConsoleManager::Get().FindConsoleVariable(*Switch))
		{
			OldValues.Add(Switch, Variable->GetInt());
			Variable->Set(1, ECVF_SetByConsole);
		}
	}
}

void AMapDebug::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	for (const TPair<FString, int32>& Old : OldValues)
	{
		if (IConsoleVariable* Variable = IConsoleManager::Get().FindConsoleVariable(*Old.Key))
		{
			Variable->Set(Old.Value, ECVF_SetByConsole);
		}
	}
	Super::EndPlay(EndPlayReason);
}
