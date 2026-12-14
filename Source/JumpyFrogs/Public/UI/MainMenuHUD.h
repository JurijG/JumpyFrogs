// Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "MainMenuHUD.generated.h"

/**
 * 
 */


UENUM()
enum class EJumpyFrogsDrawScreen: uint8
{
	StartMenu,
	LevelTypes,
	LevelSelect,	
	Library,
	Language,
	ChineseType,
	Credits,
	ResetConfirmation,
	Reset2ndConfirmation
};
UENUM()
enum class ELevelType : uint8
{
	Classic,
	Teleporters,
	Wizards,
	TeleportWizards
};
UENUM()
enum class ELevelSelectScreen : uint8
{
	OneToTwelve,
	ThirteenToTwentyFour,
	TwentyFiveToThirtySix,
	ThirtySevenToFourthyEight
};

class UFactsWidget;


UCLASS()
class JUMPYFROGS_API AMainMenuHUD : public AHUD
{
	GENERATED_BODY()

	AMainMenuHUD();

protected:

	virtual void BeginPlay() override;

	UFUNCTION()
	virtual void DrawHUD() override;

	virtual void NotifyHitBoxClick(FName BoxName) override;

	
	bool bSwissKnife = false;
	bool bSoundOn = true;
	bool bSocialMedia = false;
	//bool IsSaveProgressOn = false;
	
	/*bool bDrawClassicL = false;
	bool bDrawTeleporterL = false;
	bool bDrawTeleporterBombL = false;
	bool bDrawBombL = false;
	bool bDrawLock = false;
	bool bDrawCreditsNames = false;*/

	//bool bDrawAreYouSure = false;
	//bool bDrawAreYouAbsSure = false;
	//bool bDrawLoadingScreen = true;



	//UFUNCTION(BlueprintCallable, Category = JumpyFrogs)
	//void SaveRestoredPurchase();
	//UFUNCTION(BlueprintCallable, Category = JumpyFrogs)
	//void SavePurchase();
	//UFUNCTION(BlueprintCallable, Category = JumpyFrogs)
	//void PurchaseFailed();
	//UFUNCTION(BlueprintCallable, Category = JumpyFrogs)
	//void RestoreFailed(FText OutMessage);

	//bool bDrawThankYou = false;
	//bool bDrawPurchaseFailed = false;
	//bool bDrawRestoreSuccessful = false;
	//bool bDrawPleaseWait = false;
	//bool bDrawRestoreFailed = false;

	UTexture2D* MainMenuTexture;
	UTexture2D* CreditsText;
	UTexture2D* ChinaLangSel;
	UTexture2D* Flags;
	UTexture2D* Achievements;
	UTexture2D* Stars;
	UTexture2D* ButtonColors;
	UTexture2D* Buttons1;
	UTexture2D* Buttons2;
	UTexture2D* Arrows;
	UTexture2D* GreenLayer;
	UTexture2D* WideButton;
	UTexture2D* LevelSelectFrontMenu;
	UTexture2D* LockTexture;;
	UTexture2D* PlayLevelMenu_1;
	UTexture2D* PlayLevelMenu_2;
	UTexture2D* PlayLevelMenu_3;
	UTexture2D* PlayLevelMenu_4;
	
	void TurnSoundOnOff();
	void LoadScreenTexts();
	void LoadRatingLimits();
	
	
	UDataTable* RatingStarsDT;
	UDataTable* LibDataTable;
	UDataTable* LibDataTableSlovenian;
	UDataTable* LibDataTableChinese;
	UDataTable* LibDataTableTrChinese;
	UDataTable* ScreenTextDataTable;
	UDataTable* AchDT;

	TArray<FVector2D> Buttons;
	TArray<FString> ScreenTexts;
	TArray<FString> AchievTexts;

	TArray <int32> HS2StarsLimitArray;
	TArray <int32> HS3StarsLimitArray;

	FVector2D FlagUVPos = FVector2D::ZeroVector;

	uint8 SelLang = 0;
	int32 TipsIndex = 0;
	int32 DeltaLevel = 0;
	float FontScale = 1.4f;

	void LoadLevel();
	void LoadTextsAtStart();
	void LoadScrOff();
	void LoadTheTips();
	void SaveLanguage();
	void UpdateFrogFact();

	UFUNCTION(BlueprintImplementableEvent, category = JumpyFrogsHUD_BP)
	void ShowLeaderboard();
	UFUNCTION(BlueprintImplementableEvent, category = JumpyFrogsHUD_BP)
	void ShowAchievements();

private:

	EJumpyFrogsDrawScreen CurrentScreen = EJumpyFrogsDrawScreen::StartMenu;
	ELevelSelectScreen LevelSelect = ELevelSelectScreen::OneToTwelve;
	ELevelType LevelType = ELevelType::Classic;

	FLinearColor MyColor = FLinearColor(0.701f, 0.68f, 0.672f);
	FLinearColor MyColorDark = FColor::Black;

	int32 CurrentLevel = 1;

	/*UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UFactsWidget> FactsUserWidgetReference;
	UPROPERTY(EditAnywhere, Category = "UI")
	UFactsWidget* FactsUserWidget;*/


	//TArray <bool> UnlockedArray;
	//TArray <int32> HighScoreArray;

	TSharedPtr<class SFrogFacts>  FrogFactsWidget;
	TSharedPtr<class SWidget>  FrogFactsContainer;
	TArray <FString> TheTipsArray;

	UPROPERTY() UFont* HUDFont; //placeholder to know which font is actively selected, used in DrawText function
	UPROPERTY() UFont* JFont; //my jumpy frogs custom font
	UPROPERTY() UFont* ChineseFont; //chinese font
};
