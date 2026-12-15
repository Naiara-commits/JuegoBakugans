#include "UI/BakuganUserSettings.h"

#include "AudioDevice.h"
#include "AudioDeviceManager.h"
#include "Engine/Engine.h"

UBakuganUserSettings* UBakuganUserSettings::Get()
{
	// Fails loudly if DefaultEngine.ini doesn't point GameUserSettingsClassName at this class
	return CastChecked<UBakuganUserSettings>(GEngine->GetGameUserSettings());
}

void UBakuganUserSettings::SetMasterVolume(float Volume)
{
	MasterVolume = FMath::Clamp(Volume, 0.f, 1.f);
	ApplyVolume();
}

void UBakuganUserSettings::ApplyVolume() const
{
	// PIE gives each world its own audio device, so set every device, not just the main one
	if (FAudioDeviceManager* Devices = GEngine ? GEngine->GetAudioDeviceManager() : nullptr)
	{
		const float Volume = MasterVolume;
		Devices->IterateOverAllDevices([Volume](Audio::FDeviceId, FAudioDevice* Device)
		{
			Device->SetTransientPrimaryVolume(Volume);
		});
	}
}

void UBakuganUserSettings::PostInitProperties()
{
	Super::PostInitProperties();

	if (!HasAnyFlags(RF_ClassDefaultObject))
	{
		FCoreUObjectDelegates::PostLoadMapWithWorld.AddUObject(this, &UBakuganUserSettings::HandlePostLoadMap);
	}
}

void UBakuganUserSettings::ApplyNonResolutionSettings()
{
	Super::ApplyNonResolutionSettings();
	ApplyVolume();
}

void UBakuganUserSettings::HandlePostLoadMap(UWorld* World)
{
	ApplyVolume();
}
