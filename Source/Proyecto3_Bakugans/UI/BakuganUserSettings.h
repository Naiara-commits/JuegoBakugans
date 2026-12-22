#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"
#include "BakuganUserSettings.generated.h"

/**
 * Player settings, saved in GameUserSettings.ini. Adds the game's own options to the engine's video ones.
 * Set as GameUserSettingsClassName in DefaultEngine.ini.
 */
UCLASS()
class PROYECTO3_BAKUGANS_API UBakuganUserSettings : public UGameUserSettings
{
	GENERATED_BODY()

public:
	static UBakuganUserSettings* Get();

	float GetMasterVolume() const { return MasterVolume; }

	/** Heard at once; saved with ApplySettings */
	void SetMasterVolume(float Volume);

	/** Sends the volume to the audio devices */
	void ApplyVolume() const;

	virtual void PostInitProperties() override;
	virtual void ApplyNonResolutionSettings() override;

private:
	/** Loading a map puts the audio device back to full volume */
	void HandlePostLoadMap(UWorld* World);

	/** 0 to 1 */
	UPROPERTY(Config)
	float MasterVolume = 1.f;
};
