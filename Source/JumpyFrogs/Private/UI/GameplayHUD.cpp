// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/GameplayHUD.h"
#include "Engine/Canvas.h"
#include "Engine/GameViewportClient.h"
#include "UObject/ConstructorHelpers.h"

#include "Interfaces/GameplayGameModeInterface.h"
//#include "GameInstances/JumpyFrogsGameInstance.h"

#include "SharedData.h"

#include "Blueprint/UserWidget.h"

//#include "UI/FactsWidget.h"
#include "UI/SFrogFacts.h"
#include "Engine/Engine.h"
#include "Engine/Texture2D.h"
#include "TimerManager.h"
#include "GameModes/JumpyFrogsGameState.h"
#include "Interfaces/JumpyFrogsGameInstanceInterface.h"

//#include "../../../../../../../Epic Games/UE_5.3/Engine/Plugins/Editor/ObjectMixer/ObjectMixer/Source/ObjectMixer/Public/Views/List/ObjectMixerEditorList.h"
//#include "Algo/RandomShuffle.h"

//#include "TimerManager.h"
//#include "Sound/SoundCue.h"
//#include "IImageWrapper.h"
//#include "IImageWrapperModule.h"
//#include "Engine/World.h"
//#include "JumpyFrogsGameModeBase.h"
//#include "JumpyFrogsGameInstance.h"
//#include "Private/CameraDirector.h"

//#include "UObject/ConstructorHelpers.h"
//#include "HAL/PlatformFilemanager.h"
//#include "Kismet/GameplayStatics.h"
//#include "Misc/LocalTimestampDirectoryVisitor.h"


AGameplayHUD::AGameplayHUD()
{

	//Buttons = {
	//	FVector2D(0.f, 0.f),
	//	FVector2D(0.f, 0.25f),
	//	FVector2D(0.f, 0.5f),
	//	FVector2D(0.f, 0.75f),
	//	FVector2D(0.25f, 0.f),
	//	FVector2D(0.25f, 0.25f),
	//	FVector2D(0.25f, 0.5f),
	//	FVector2D(0.25f, 0.75f),
	//	FVector2D(0.5f, 0.f),
	//	FVector2D(0.5f, 0.25f),
	//	FVector2D(0.5f, 0.5f),
	//	FVector2D(0.5f, 0.75f),
	//	FVector2D(0.75f, 0.f),
	//	FVector2D(0.75f, 0.25f),
	//	FVector2D(0.75f, 0.5f),
	//	FVector2D(0.75f, 0.75f),
	//};
	RandomizeButtonColors();

	// --- Achievements ---
	AchievementsList = {
		TEXT("Wet Feet"),
		TEXT("Quick Learner"),
		TEXT("Puzzle Student"),
		TEXT("Brainiac"),
		TEXT("Puzzle Expert"),
		TEXT("Magic Pioneer"),
		TEXT("Scholar of Magic"),
		TEXT("Master of Magic"),
		TEXT("Sorcerer's Apprentice"),
		TEXT("Scholar of Sorcery"),
		TEXT("Master Sorcerer"),
		TEXT("Wizard's Apprentice"),
		TEXT("Master Wizard"),
		TEXT("Brain Evolver"),
		TEXT("Strategist"),
		TEXT("Mastermind")
	};

	AchievementsListiOS = {
		TEXT("Wet_Feet"),
		TEXT("Quick_Learner"),
		TEXT("Puzzle_Student"),
		TEXT("Brainiac_"),
		TEXT("com.jurijgantar.jumpyfrogs.achievement_00"),
		TEXT("Magic_Pioneer"),
		TEXT("Scholar_of_Magic"),
		TEXT("Master_of_Magic"),
		TEXT("Sorcerers_Apprentice"),
		TEXT("Scholar_of_Sorcery"),
		TEXT("Master_Sorcerer"),
		TEXT("Wizards_Apprentice"),
		TEXT("com.jurijgantar.jumpyfrogs.achievement_01"),
		TEXT("com.jurijgantar.jumpyfrogs.achievement_02"),
		TEXT("Strategist"),
		TEXT("Mastermind")
	};
	//Buttons.Init(FVector2D::ZeroVector, 16);

	struct FConstructorStatics
	{
		// --- DataTables ---
		ConstructorHelpers::FObjectFinder<UDataTable> RatingStarsDT_Obj;
		ConstructorHelpers::FObjectFinder<UDataTable> ScreenTextDataTable_Obj;
		ConstructorHelpers::FObjectFinder<UDataTable> AchDT_Obj;

		// --- Fonts ---
		ConstructorHelpers::FObjectFinder<UFont> JFont_Obj;
		ConstructorHelpers::FObjectFinder<UFont> ChineseFont_Obj;

		// --- Textures ---
		ConstructorHelpers::FObjectFinder<UTexture2D> Achievements_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> Stars_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> HUDbuttons1_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> HUDbuttons1b_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> HUDbuttons2_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> HUDbuttonsBuy_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> GreenLayer_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> WideButton_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> LevelSelectFrontMenu_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> LockTexture_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> PlayLevelMenu_1_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> PlayLevelMenu_2_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> PlayLevelMenu_3_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> PlayLevelMenu_4_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> Flags_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> ButtonColors_Obj;

		// --- Sound ---
		//ConstructorHelpers::FObjectFinder<USoundCue> CountdownSound;

		FConstructorStatics()
			: RatingStarsDT_Obj(TEXT("/Game/DataTables/RatingStarsDT"))
			, ScreenTextDataTable_Obj(TEXT("/Game/DataTables/ScreenTextDataTable"))
			, AchDT_Obj(TEXT("/Game/DataTables/AchDataTable"))

			, JFont_Obj(TEXT("/Game/UI/JFont_Font"))
			, ChineseFont_Obj(TEXT("/Game/UI/DroidSansFallback_Font"))

			, Achievements_Obj(TEXT("/Game/UI/Textures/Achievements.Achievements"))
			, Stars_Obj(TEXT("/Game/UI/Textures/Stars.Stars"))
			, HUDbuttons1_Obj(TEXT("/Game/UI/Textures/Buttons1.Buttons1"))
			
			, HUDbuttons1b_Obj(TEXT("/Game/UI/Textures/Buttons1b.Buttons1b"))
			, HUDbuttons2_Obj(TEXT("/Game/UI/Textures/Buttons2.Buttons2"))
			, HUDbuttonsBuy_Obj(TEXT("/Game/UI/Textures/ButtonsBuy.ButtonsBuy"))
			, GreenLayer_Obj(TEXT("/Game/UI/Textures/GreenLayer.GreenLayer"))
			, WideButton_Obj(TEXT("/Game/UI/Textures/NewWideButton"))
			, LevelSelectFrontMenu_Obj(TEXT("/Game/UI/Textures/LevelSelectFrontMenu.LevelSelectFrontMenu"))
			, LockTexture_Obj(TEXT("/Game/UI/Textures/LockTexture.LockTexture"))
			, PlayLevelMenu_1_Obj(TEXT("/Game/UI/Textures/PlayLevelMenu_1.PlayLevelMenu_1"))
			, PlayLevelMenu_2_Obj(TEXT("/Game/UI/Textures/PlayLevelMenu_2.PlayLevelMenu_2"))
			, PlayLevelMenu_3_Obj(TEXT("/Game/UI/Textures/PlayLevelMenu_3.PlayLevelMenu_3"))
			, PlayLevelMenu_4_Obj(TEXT("/Game/UI/Textures/PlayLevelMenu_4.PlayLevelMenu_4"))
			, Flags_Obj(TEXT("/Game/UI/Textures/Flags"))
			, ButtonColors_Obj(TEXT("/Game/UI/Textures/ButtonColors.ButtonColors"))
		{
		}
	};

	static FConstructorStatics ConstructorStatics;

	// Assign (no null checks needed if you're confident paths are valid)
	RatingStarsDT = ConstructorStatics.RatingStarsDT_Obj.Object;
	ScreenTextDataTable = ConstructorStatics.ScreenTextDataTable_Obj.Object;
	AchDT = ConstructorStatics.AchDT_Obj.Object;

	JFont = ConstructorStatics.JFont_Obj.Object;
	ChineseFont = ConstructorStatics.ChineseFont_Obj.Object;

	Achievements = ConstructorStatics.Achievements_Obj.Object;
	Stars = ConstructorStatics.Stars_Obj.Object;
	Buttons1 = ConstructorStatics.HUDbuttons1_Obj.Object;
	HUDbuttons1b = ConstructorStatics.HUDbuttons1b_Obj.Object;
	Buttons2 = ConstructorStatics.HUDbuttons2_Obj.Object;
	HUDbuttonsBuy = ConstructorStatics.HUDbuttonsBuy_Obj.Object;
	GreenLayer = ConstructorStatics.GreenLayer_Obj.Object;
	WideButton = ConstructorStatics.WideButton_Obj.Object;
	LevelSelectFrontMenu = ConstructorStatics.LevelSelectFrontMenu_Obj.Object;
	LockTexture = ConstructorStatics.LockTexture_Obj.Object;
	PlayLevelMenu_1 = ConstructorStatics.PlayLevelMenu_1_Obj.Object;
	PlayLevelMenu_2 = ConstructorStatics.PlayLevelMenu_2_Obj.Object;
	PlayLevelMenu_3 = ConstructorStatics.PlayLevelMenu_3_Obj.Object;
	PlayLevelMenu_4 = ConstructorStatics.PlayLevelMenu_4_Obj.Object;
	ButtonColors = ConstructorStatics.ButtonColors_Obj.Object;
}


void AGameplayHUD::DrawHUD()
{
	Super::DrawHUD();


	if (true)
	{
		//debug test:
		FIntPoint ViewportSize;
		GetOwningPlayerController()->GetViewportSize(
			ViewportSize.X,
			ViewportSize.Y
		);

		FString DebugText = FString::Printf(
			TEXT("Canvas: %d x %d\nViewport: %d x %d \nOrgX: %.0f , OrgY %.0f"),
			// TEXT("Canvas: %.0f x %.0f\nViewport: %.0f x %.0f"),
			Canvas->SizeX,
			Canvas->SizeY,
			ViewportSize.X,
			ViewportSize.Y,
			Canvas->OrgX,
			Canvas->OrgY
		);
		float DebugTextWidth;
		float DebugTextHeight;
		GetTextSize(
			DebugText,
			DebugTextWidth,
			DebugTextHeight,
			nullptr,
			2.f
		);
		DrawText(
			DebugText,
			FLinearColor::Black,
			Canvas->SizeX * 0.5f - (DebugTextWidth * 0.2f),
			Canvas->SizeY * 0.15f, 0, 2.f, false
		);
		Canvas->K2_DrawBox(
			FVector2D(0.0f, 0.0f),
			FVector2D(Canvas->SizeX, Canvas->SizeY),
			3.0f,
			FLinearColor::Green
		);
	}

	AJumpyFrogsGameState* CurrentGameState = GetWorld()->GetGameState<AJumpyFrogsGameState>();
	if (!CurrentGameState || !Canvas)
	{
		return;
	}
	FVector2D SD = FVector2D(Canvas->SizeX, Canvas->SizeY);
	CurrentGameState->SetLastDrawCanvasSize(SD);// TODO: Re-enable Canvas-size fallback if GetViewportSize()
	
	float IconSize = SD.X / 12;
	FVector2D IconHitBox = FVector2D(IconSize, IconSize);
	if (CurrentScreen == EGameplayScreen::Playing)
	{
		FVector2D TimeTextSize;

		DrawTexture(ButtonColors, 0.0f, 0.0f, IconSize, IconSize, Buttons[15].X, Buttons[15].Y, 0.25f, 0.25f);
		DrawTexture(Buttons1, 0.0f, 0.0f, IconSize, IconSize, 0.0f, 0.0f, 0.25f, 0.25f);
		AddHitBox(FVector2D(0.0f, 0.0f), IconHitBox, "Pause", false);

		FString skor = FString::FromInt(Score);
		GetTextSize(skor, (float&)TimeTextSize.X, (float&)TimeTextSize.Y, JFont, FontScale);
		DrawText(skor, MyColorDark, SD.X - TimeTextSize.X - SD.X / 100, 0.0f, JFont, FontScale);
	}
	else if (CurrentScreen == EGameplayScreen::Paused)
	{
		float IconSizeXY = SD.X / 16 * 10 / 6;
		if (UObject* GI = (UObject*)GetWorld()->GetGameInstance())
		{
			if (GI->Implements<UJumpyFrogsGameInstanceInterface>())
			{
				const int32 CurrentLevel = IJumpyFrogsGameInstanceInterface::Execute_GetCurrentLevel(GI);
				//restart button
				DrawTexture(ButtonColors, 0, 0, IconSizeXY, IconSizeXY, Buttons[3].X, Buttons[3].Y, 0.25f, 0.25f);
				DrawTexture(Buttons1, 0, 0, IconSizeXY, IconSizeXY, 0.0f, 0.25f, 0.25f, 0.25f);
				AddHitBox(FVector2D(0, 0), FVector2D(IconSizeXY, IconSizeXY), "Restart", false);

				//Next Level button
				DrawTexture(ButtonColors, IconSizeXY, 0, IconSizeXY, IconSizeXY, Buttons[5].X, Buttons[5].Y, 0.25f, 0.25f);
				DrawTexture(Buttons2, IconSizeXY, 0, IconSizeXY, IconSizeXY, 0.5f, 0.75f, 0.25f, 0.25f);
				if (bIsNextLevelUnlocked) //get unlocked level array for next level
				{
					AddHitBox(FVector2D(IconSizeXY, 0), FVector2D(IconSizeXY, IconSizeXY), "NextLevel", false);
				}
				else
				{
					DrawTexture(Buttons1, IconSizeXY, 0, IconSizeXY, IconSizeXY, 0.75f, 0.75f, 0.25f, 0.25f);
				}
				//////level select button
				//DrawTexture(ButtonColors, 0, IconSizeXY, IconSizeXY, IconSizeXY, Buttons[2].X, Buttons[2].Y, 0.25f, 0.25f);
				//DrawTexture(Buttons1, 0, IconSizeXY,  IconSizeXY, IconSizeXY, 0.25f, 0.5f, 0.25f, 0.25f);
				//AddHitBox(FVector2D(0, IconSizeXY), FVector2D(IconSizeXY, IconSizeXY), "LevelSelect", false);

				//Home menu button
				DrawTexture(ButtonColors, IconSizeXY, IconSizeXY, IconSizeXY, IconSizeXY, Buttons[1].X, Buttons[1].Y, 0.25f, 0.25f);
				DrawTexture(Buttons1, IconSizeXY, IconSizeXY, IconSizeXY, IconSizeXY, 0.25f, 0.0f, 0.25f, 0.25f);
				AddHitBox(FVector2D(IconSizeXY, IconSizeXY), FVector2D(IconSizeXY, IconSizeXY), "HomeMenu", false);

				//play button continue
				DrawTexture(Buttons1, SD.X / 2 - IconSizeXY * 0.8f, SD.Y / 2 - IconSizeXY * 0.8f, IconSizeXY * 1.6f, IconSizeXY * 1.6f, 0.5f, 0.0f, 0.5f, 0.5f);
				AddHitBox(FVector2D(SD.X / 2 - IconSizeXY * 0.8f, SD.Y / 2 - IconSizeXY * 0.8f), FVector2D(IconSizeXY * 1.6f, IconSizeXY * 1.6f), "Continue", false);

				FVector2D TimeTextSize;
				FString skor = FString::FromInt(Score);
				GetTextSize(skor, (float&)TimeTextSize.X, (float&)TimeTextSize.Y, JFont, FontScale);
				DrawText(skor, MyColorDark, SD.X - TimeTextSize.X * 2.f, 0.0f, JFont, FontScale);
			}
		}
	}
	else if (CurrentScreen == EGameplayScreen::GameOver)
	{
		if (UObject* GI = (UObject*)GetWorld()->GetGameInstance())
		{
			if (GI->Implements<UJumpyFrogsGameInstanceInterface>())
			{
				const int32 CurrentLevel = IJumpyFrogsGameInstanceInterface::Execute_GetCurrentLevel(GI);

				AddHitBox(FVector2D(0.0f, 0.0f), SD, "EmptyHitBox", false); //empty hit box so we dont click anything in the level
				DrawTexture(GreenLayer, SD.X / 2 - SD.X / 16 * 5, SD.X / 2 / 2.9f, SD.X / 16 * 10, SD.X / 16 * 4, 0.0f, 0.25f, 1.0f, 0.75f);
				float FontSizze = 1.2f;
				FVector2D GameWonTextSize;
				int32 aewf; int32 TypeNmbr;
				if (CurrentLevel < 100) { aewf = CurrentLevel;	TypeNmbr = 1; }
				else if (CurrentLevel < 200) { aewf = CurrentLevel - 100; TypeNmbr = 2; }
				else if (CurrentLevel < 300) { TypeNmbr = 3; aewf = CurrentLevel - 200; }
				else { aewf = CurrentLevel - 300; TypeNmbr = 4; }
				//	FString LvlNmb = FString::FromInt(CurrentLevel);
				FString LevComp = (ScreenTexts[0] + FString::FromInt(TypeNmbr) + (TEXT(" - ") + FString::FromInt(aewf) + ScreenTexts[1]));// ("  Failed")));
				GetTextSize(LevComp, (float&)GameWonTextSize.X, (float&)GameWonTextSize.Y, HUDFont, FontSizze);

				for (int32 i = 0; i < 70; i++)
				{
					if (GameWonTextSize.X > SD.X / 1.8f)
					{
						FontSizze -= 0.01f;
						GetTextSize(LevComp, (float&)GameWonTextSize.X, (float&)GameWonTextSize.Y, HUDFont, FontSizze);
					}
					else { break; }
				}
				DrawText(LevComp, MyColor, (SD.X - GameWonTextSize.X) / 2.0f, SD.X / 5, HUDFont, FontSizze);

				FVector2D IconSizeR(FVector2D(SD.X / 16 * 10 / 6, SD.X / 16 * 10 / 6));
				float IconYPos = SD.X / 16 * 8 / 2 + IconSizeR.X / 3; //SD.X * 3 / 8

				/*DrawTexture(HUDbuttons1b, (SD.X / 16 * 8 - SD.X / 16 * 10 / 2) + SD.X / 16 * 10 / 6 - IconSizeR.X / 2.0f, IconYPos, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.25f, 0.75f, 0.25f, 0.25f);
				AddHitBox(FVector2D((SD.X / 16 * 8 - SD.X / 16 * 10 / 2) + SD.X / 16 * 10 / 6 - IconSizeR.X / 2.0f, IconYPos), IconSizeR, "LevelSelect", false);*/

				DrawTexture(HUDbuttons1b, SD.X / 16 * 8 - SD.X / 18, IconYPos, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.0f, 0.25f, 0.25f, 0.25f);
				AddHitBox(FVector2D(SD.X / 16 * 8 - SD.X / 18, IconYPos), IconSizeR, "Restart", false);

				//Next Level button
				if (bIsNextLevelUnlocked)
				{
					DrawTexture(HUDbuttons1b, (SD.X / 16 * 8 + SD.X / 16 * 10 / 2) - SD.X / 16 * 10 / 6 * 2 + IconSizeR.X / 2.0f, IconYPos, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.0f, 0.75f, 0.25f, 0.25f);
					AddHitBox(FVector2D((SD.X / 16 * 8 + SD.X / 16 * 10 / 2) - SD.X / 16 * 10 / 6 * 2 + IconSizeR.X / 2.0f, IconYPos), IconSizeR, "NextLevel", false);
				}
				else
				{
					DrawTexture(HUDbuttons1b, (SD.X / 16 * 8 + SD.X / 16 * 10 / 2) - SD.X / 16 * 10 / 6 * 2 + IconSizeR.X / 2.0f, IconYPos, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.5f, 0.5f, 0.25f, 0.25f);
				}

			}
		}
		
		////////////////////////////////////////////////////////
		/*
		AddHitBox(FVector2D(0.0f, 0.0f), SD, "EmptyHitBox", false); //empty hit box so we dont click anything in the level
		DrawTexture(GreenLayer, SD.X / 16 * 8 - SD.X / 16 * 10 / 2, SD.X / 16 * 8 / 2 , SD.X / 16 * 10, SD.X / 16*4, 0.0f, 0.0f, 1.0f, 1.0f);

		FVector2D IconSizeR(FVector2D (SD.X / 16 * 10 / 6, SD.X / 16 * 10 / 6));
		//restart button
		DrawTexture(Buttons1, SD.X / 16 * 8 - SD.X/18 , SD.X / 16 * 8 / 2 + SD.X / 8 , (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.0f, 0.25f, 0.25f, 0.25f);
		AddHitBox(FVector2D(SD.X / 16 * 8 - SD.X / 18, SD.X *3 /8 ), IconSizeR, "Restart", false);

		//Next Level button
		if (!UnlockedArray[CurrentLevel])
		{
		DrawTexture(Buttons1, (SD.X / 16 * 8 + SD.X / 16 * 10 / 2) - SD.X / 16 * 10 / 6 * 2, SD.X / 16 * 8 / 2 + SD.X / 8, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.0f, 0.75f, 0.25f, 0.25f);
		AddHitBox(FVector2D((SD.X / 16 * 8 + SD.X / 16 * 10 / 2) - SD.X / 16 * 10 / 6 * 2, SD.X * 3 / 8), IconSizeR, "NextLevel", false);
		}
		else
		{
		DrawTexture(Buttons1, (SD.X / 16 * 8 + SD.X / 16 * 10 / 2) - SD.X / 16 * 10 / 6 * 2, SD.X / 16 * 8 / 2 + SD.X / 8, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.5f, 0.5f, 0.25f, 0.25f);
		}

		//Level Select button
		DrawTexture(Buttons1, (SD.X / 16 * 8 - SD.X / 16 * 10 / 2) + SD.X / 16 * 10 / 6, SD.X / 16 * 8 / 2 + SD.X / 8, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.25f, 0.75f, 0.25f, 0.25f);
		AddHitBox(FVector2D((SD.X / 16 * 8 - SD.X / 16 * 10 / 2) + SD.X / 16 * 10 / 6, SD.X * 3 / 8), IconSizeR, "LevelSelect", false);*/
	}
	else if (CurrentScreen == EGameplayScreen::GameWon)
	{
		if (UObject* GI = (UObject*)GetWorld()->GetGameInstance())
		{
			if (GI->Implements<UJumpyFrogsGameInstanceInterface>())
			{
				const int32 CurrentLevel = IJumpyFrogsGameInstanceInterface::Execute_GetCurrentLevel(GI);

				float FontSizze = 1.2f;
				AddHitBox(FVector2D(0.0f, 0.0f), SD, "EmptyHitBox", false, 0); //empty hit box so we dont click anything in the level
				DrawTexture(GreenLayer, SD.X / 8, SD.X / 12, 6 * SD.X / 8, SD.X / 2 - SD.X / 8, 0.0f, 0.25f, 1.0f, 0.75f);

				// draw Level completed Text
				FVector2D GameWonTextSize;
				int32 aewf; int32 TypeNmbr;
				if (CurrentLevel < 100) { aewf = CurrentLevel;	TypeNmbr = 1; }
				else if (CurrentLevel < 200) { aewf = CurrentLevel - 100; TypeNmbr = 2; }
				else if (CurrentLevel < 300) { TypeNmbr = 3; aewf = CurrentLevel - 200; }
				else { aewf = CurrentLevel - 300; TypeNmbr = 4; }
				//	FString LvlNmb = FString::FromInt(CurrentLevel);
				FString LevComp = (ScreenTexts[0] + FString::FromInt(TypeNmbr) + (TEXT(" - ") + FString::FromInt(aewf) + ScreenTexts[2]));
				GetTextSize(LevComp, (float&)GameWonTextSize.X, (float&)GameWonTextSize.Y, HUDFont, FontSizze);

				//if(bAdjustText)
				//{
				//bAdjustText = false;
				for (int32 i = 0; i < 70; i++)
				{
					if (GameWonTextSize.X > SD.X / 1.8f)
					{
						FontSizze -= 0.01f;
						GetTextSize(LevComp, (float&)GameWonTextSize.X, (float&)GameWonTextSize.Y, HUDFont, FontSizze);
					}
					else { break; }
				}
				//now check if the up and down space is less then 0.42 * SD.Y, meaning 42% of height
				float velikostY = GameWonTextSize.Y + 4 * (GameWonTextSize.Y * 0.75f);
				for (int32 i = 0; i < 70; i++)
				{
					if (velikostY > SD.Y * 0.42f)
					{
						FontSizze -= 0.01f;
						GetTextSize(LevComp, (float&)GameWonTextSize.X, (float&)GameWonTextSize.Y, HUDFont, FontSizze);
						velikostY = GameWonTextSize.Y + 4 * (GameWonTextSize.Y * 0.75f);
					}
					else if (velikostY < SD.Y * 0.38f)
					{
						FontSizze += 0.01f;
						GetTextSize(LevComp, (float&)GameWonTextSize.X, (float&)GameWonTextSize.Y, HUDFont, FontSizze);
						velikostY = GameWonTextSize.Y + 4 * (GameWonTextSize.Y * 0.75f);
					}
					else { break; }
				}
				//}
				//FLinearColor MyColor = FLinearColor(0.287f, 0.25f, 0.25f);
				DrawText(LevComp, MyColor, (SD.X - GameWonTextSize.X) / 2.0f, SD.X / 11, HUDFont, FontSizze);

				// draw Level Score text
				//LevComp = (TEXT("Level Score:      ") + FString::FromInt(Score) );
				LevComp = (TEXT("123456789"));
				GetTextSize(LevComp, (float&)GameWonTextSize.X, (float&)GameWonTextSize.Y, HUDFont, FontSizze * 0.75f);
				float distnc = GameWonTextSize.X;
				LevComp = ScreenTexts[4];//(TEXT("Level Score:"));
				GetTextSize(LevComp, (float&)GameWonTextSize.X, (float&)GameWonTextSize.Y, HUDFont, FontSizze * 0.75f);
				float TextDist = GameWonTextSize.X;

				//LevComp = (TEXT("Level Score:"));
				//GetTextSize(LevComp, (float&)GameWonTextSize.X, (float&)GameWonTextSize.Y, HUDFont, 0.9f);
				DrawText(LevComp, MyColor, (SD.X / 2 - TextDist), SD.X / 11 + GameWonTextSize.Y + SD.X / 60, HUDFont, FontSizze * 0.75f);

				LevComp = (FString::FromInt(Score));
				GetTextSize(LevComp, (float&)GameWonTextSize.X, (float&)GameWonTextSize.Y, HUDFont, FontSizze * 0.75f);
				DrawText(LevComp, MyColor, (SD.X / 2 + distnc - GameWonTextSize.X), SD.X / 11 + GameWonTextSize.Y + SD.X / 60, HUDFont, FontSizze * 0.75f);

				FVector2D StarsUVPos;
				if (Score > ThreeStarsLimit) //if total score is higher than the three stars limit
				{
					//stars = ThreeStars;
					StarsUVPos = FVector2D(0.0f, 0.0f);
					///StarsUVPos = FVector2D(0.0f, 00 );
					StarsNumb = 3;
				}
				else if (Score > TwoStarsLimit)//if total score is higher than the two stars limit
				{
					//stars = TwoStars;
					StarsUVPos = FVector2D(0.0f, 0.333333f); StarsNumb = 2;
				}
				else {
					StarsUVPos = FVector2D(0.0f, 0.666666f); StarsNumb = 1;
				}// we only get one star
				DrawTexture(Stars, (SD.X / 2.0f - GameWonTextSize.Y * 2.8f + distnc), SD.X / 11 + GameWonTextSize.Y * 4 + SD.X / 60, GameWonTextSize.Y * 3.0f, GameWonTextSize.Y, StarsUVPos.X, StarsUVPos.Y, 1.0f, 0.333333f);
				//DrawTexture(OneStar, (SD.X / 2.0f + distnc - Widtt), SD.X / 11 + GameWonTextSize.Y * 4 + SD.X / 60, GameWonTextSize.Y * 3, GameWonTextSize.Y, 0.0f, 0.0f, 0.75f, 0.25f);

				// draw Rating text
				LevComp = ScreenTexts[7];// (TEXT("Rating:"));// +FString::FromInt(Score));
				GetTextSize(LevComp, (float&)GameWonTextSize.X, (float&)GameWonTextSize.Y, HUDFont, FontSizze * 0.75f);
				DrawText(LevComp, MyColor, (SD.X / 2.0f - GameWonTextSize.X), SD.X / 11 + GameWonTextSize.Y * 4 + SD.X / 60, HUDFont, FontSizze * 0.75f);
				// draw Rating Stars
				//GetSizeX()
				FVector2D IconSizeR(FVector2D(SD.X / 16 * 10 / 7, SD.X / 16 * 10 / 7));
				float LayerSizeX = SD.X * 6 / 8;
				FVector2D IconSize2 = FVector2D(LayerSizeX / 8, LayerSizeX / 8);
				float Presledek = 3 * SD.X / 16;
				float PosX = SD.X / 8 + Presledek / 2 - IconSizeR.X / 2;
				float PosY = SD.X / 12 + (SD.X / 2 - SD.X / 8) - IconSize2.X * 1.25f;
				if (Score > HighScore)
				{
					DrawTexture(HUDbuttons1b, SD.X / 8 + LayerSizeX - IconSize2.X * 1.75f, PosY - IconSize2.X * 1.6f, IconSize2.X, IconSize2.Y, 0.5f, 0.25f, 0.25f, 0.25f);
				}
				//draw facebook share button
				//DrawTexture(HUDbuttons1b, SD.X / 8 + IconSize2.X / 2.0f, PosY, IconSize2.X, IconSize2.X, 0.25f, 0.25f, 0.25f, 0.25f);
				//restart button
				DrawTexture(HUDbuttons1b, SD.X / 8 + LayerSizeX / 2 + IconSize2.X / 2.0f, PosY, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.0f, 0.25f, 0.25f, 0.25f);
				//Level Select button
				DrawTexture(HUDbuttons1b, SD.X / 8 + LayerSizeX / 4 + IconSize2.X / 2.0f, PosY, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.25f, 0.75f, 0.25f, 0.25f);
				//if(!bAchievementUnlocked && !bNewLevUnlocked && !BlockClicks)
				//{
				if (!bAchievementUnlocked && !bBlockClicks)
				{
					//AddHitBox(FVector2D(SD.X / 8 + IconSize2.X / 2.0f, PosY), IconSize2, "FacebookShare", false, 1);
					AddHitBox(FVector2D(SD.X / 8 + LayerSizeX / 2 + IconSize2.X / 2.0f, PosY), IconSizeR, "Restart", false, 1);
					//AddHitBox(FVector2D(SD.X / 8 + LayerSizeX / 4 + IconSize2.X / 2.0f, PosY), IconSizeR, "LevelSelect", false, 1);
				}
				//Next Level button
				if (bIsNextLevelUnlocked)
				{
					DrawTexture(HUDbuttons1b, SD.X / 8 + LayerSizeX - IconSize2.X * 1.5f, PosY, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.0f, 0.75f, 0.25f, 0.25f);
					if (!bAchievementUnlocked && !bBlockClicks)
					{
						AddHitBox(FVector2D(SD.X / 8 + LayerSizeX - IconSize2.X * 1.5f, PosY), IconSizeR, "NextLevel", false, 1);
					}
				}
				else
				{
					DrawTexture(HUDbuttons1b, SD.X / 8 + LayerSizeX - IconSize2.X * 1.5f, PosY, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.5f, 0.5f, 0.25f, 0.25f);
				}


				float FontForTime = 1.4f;
				//Achievements stuff, if unlocked it shows otherwise it doesnt show
				if (bAchievementUnlocked)
				{
					if (bDrawAchBig)
					{
						AddHitBox(FVector2D(0.0f, 0.0f), SD, "WonHitBox", false, 1); //empty hit box so we dont click anything in the level
						FVector2D BoxSize = FVector2D(SD.X / 2, SD.X / 4);
						DrawTexture(GreenLayer, (SD.X / 2 - BoxSize.Y * 1.1f / 2), (SD.Y / 2 - SD.X / 8 * 1.1f), BoxSize.Y * 1.1f, BoxSize.Y * 1.1f, 0.0f, 0.25f, 1.0f, 0.75f);
						DrawTexture(Achievements, SD.X / 2 - BoxSize.Y / 2, SD.Y / 2 - SD.X / 8, BoxSize.Y, BoxSize.Y, AchievUVx, AchievUVy, 0.25f, 0.25f);
						AddHitBox(FVector2D(SD.X / 2 - BoxSize.Y / 2, SD.Y / 2 - SD.X / 8), FVector2D(BoxSize.Y, BoxSize.Y), "AchBigClicked", true, 1);
					}
					else if (bShowNormalAch)
					{
						AddHitBox(FVector2D(0.0f, 0.0f), SD, "WonHitBox", false, 1); //empty hit box so we dont click anything in the level
						FVector2D BoxSize = FVector2D(SD.X / 2, SD.X / 4);
						DrawTexture(GreenLayer, SD.X / 4, SD.Y / 2 - SD.X / 8, BoxSize.X, BoxSize.Y, 0.0f, 0.25f, 1.0f, 0.75f);
						if (!bNewLevUnlocked)
						{
							AddHitBox(FVector2D(SD.X / 4, SD.Y / 2 - SD.X / 8), BoxSize, "AchievementClicked", true, 1);
						}
						float Fntsizz = 1.0f;
						//FString LevComp = (TEXT(" Achievement Unlocked: "));
						LevComp = ScreenTexts[8];
						for (int32 i = 0; i < 100; i++)
						{
							GetTextSize(LevComp, (float&)GameWonTextSize.X, (float&)GameWonTextSize.Y, HUDFont, Fntsizz);
							if (GameWonTextSize.X > BoxSize.X * 0.99f)
							{
								Fntsizz -= 0.01f;
							}
							else
							{
								break;
							}
						}
						for (int32 i = 0; i < 100; i++)
						{
							GetTextSize(LevComp, (float&)GameWonTextSize.X, (float&)GameWonTextSize.Y, HUDFont, Fntsizz);
							if (GameWonTextSize.X < BoxSize.X * 0.8f)
							{
								Fntsizz += 0.01f;
							}
							else
							{
								break;
							}
						}
						DrawText(LevComp, MyColor, (SD.X / 2.0f - GameWonTextSize.X / 2.0f), SD.Y / 2 - SD.X / 16 - GameWonTextSize.Y / 2, HUDFont, Fntsizz);

						float IconYPos = SD.X / 16 * 8 / 2 + IconSizeR.X / 3; //SD.X * 3 / 8
						//LevComp = AchievementsList[AchIndex] + " ";
						LevComp = AchievTexts[AchIndex] + " ";
						Fntsizz = 1.0f;
						for (int32 i = 0; i < 100; i++)
						{
							GetTextSize(LevComp, (float&)GameWonTextSize.X, (float&)GameWonTextSize.Y, HUDFont, Fntsizz);
							if (GameWonTextSize.X > BoxSize.X - IconSizeR.X * 2.05f)
							{
								Fntsizz -= 0.01f;
							}
							else
							{
								break;
							}
						}
						for (int32 i = 0; i < 100; i++)
						{
							GetTextSize(LevComp, (float&)GameWonTextSize.X, (float&)GameWonTextSize.Y, HUDFont, Fntsizz);
							if (GameWonTextSize.X < BoxSize.X - IconSizeR.X * 2.25f)
							{
								Fntsizz += 0.01f;
							}
							else
							{
								break;
							}
						}
						DrawText(LevComp, MyColor, SD.X / 4 + IconSizeR.X * 1.8f + (BoxSize.X - IconSizeR.X * 2.0f) / 2 - GameWonTextSize.X / 2, IconYPos + IconSizeR.X / 2.0f - GameWonTextSize.Y / 2.0f, HUDFont, Fntsizz);

						float XPoss = (SD.X / 16 * 8 - SD.X / 16 * 10 / 2) + SD.X / 16 * 10 / 6 - IconSizeR.X / 2.0f;
						DrawTexture(Achievements, XPoss + IconSizeR.X * 0.5f, IconYPos, (float&)IconSizeR.X, (float&)IconSizeR.Y, AchievUVx, AchievUVy, 0.25f, 0.25f);
						if (!bNewLevUnlocked)
						{
							AddHitBox(FVector2D(XPoss + IconSizeR.X * 0.5f, IconYPos), FVector2D(IconSizeR.X, IconSizeR.Y), "AchEnlarge", true, 2);
						}

					}
					else if (bShowGlobAch)//show global achievements
					{
						AddHitBox(FVector2D(0.0f, 0.0f), SD, "WonHitBox", false, 1); //empty hit box so we dont click anything in the level
						FVector2D BoxSize = FVector2D(SD.X / 2, SD.X / 4);
						DrawTexture(GreenLayer, SD.X / 4, SD.Y / 2 - SD.X / 8, BoxSize.X, BoxSize.Y, 0.0f, 0.25f, 1.0f, 0.75f);
						AddHitBox(FVector2D(SD.X / 4, SD.Y / 2 - SD.X / 8), BoxSize, "AchStCl", true, 1);
						float Fntsizz = 1.0f;
						//FString LevComp = (TEXT(" Achievement Unlocked: "));
						LevComp = ScreenTexts[8];
						for (int32 i = 0; i < 100; i++)
						{
							GetTextSize(LevComp, (float&)GameWonTextSize.X, (float&)GameWonTextSize.Y, HUDFont, Fntsizz);
							if (GameWonTextSize.X > BoxSize.X * 0.99f)
							{
								Fntsizz -= 0.01f;
							}
							else
							{
								break;
							}
						}
						for (int32 i = 0; i < 100; i++)
						{
							GetTextSize(LevComp, (float&)GameWonTextSize.X, (float&)GameWonTextSize.Y, HUDFont, Fntsizz);
							if (GameWonTextSize.X < BoxSize.X * 0.8f)
							{
								Fntsizz += 0.01f;
							}
							else
							{
								break;
							}
						}
						DrawText(LevComp, MyColor, (SD.X - GameWonTextSize.X) / 2.0f, SD.Y / 2 - SD.X / 16 - GameWonTextSize.Y / 2, HUDFont, Fntsizz);

						float IconYPos = SD.X / 16 * 8 / 2 + IconSizeR.X / 3; //SD.X * 3 / 8
						//LevComp = AchievementsList[GlobAchIndex+12] + " ";
						LevComp = AchievTexts[GlobAchIndex + 12] + " ";
						Fntsizz = 1.0f;
						for (int32 i = 0; i < 100; i++)
						{
							GetTextSize(LevComp, (float&)GameWonTextSize.X, (float&)GameWonTextSize.Y, HUDFont, Fntsizz);
							if (GameWonTextSize.X > BoxSize.X - IconSizeR.X * 2.05f)
							{
								Fntsizz -= 0.01f;
							}
							else
							{
								break;
							}
						}
						for (int32 i = 0; i < 100; i++)
						{
							GetTextSize(LevComp, (float&)GameWonTextSize.X, (float&)GameWonTextSize.Y, HUDFont, Fntsizz);
							if (GameWonTextSize.X < BoxSize.X - IconSizeR.X * 2.25f)
							{
								Fntsizz += 0.01f;
							}
							else
							{
								break;
							}
						}
						DrawText(LevComp, MyColor, SD.X / 4 + IconSizeR.X * 1.8f + (BoxSize.X - IconSizeR.X * 2.0f) / 2 - GameWonTextSize.X / 2, IconYPos + IconSizeR.X / 2.0f - GameWonTextSize.Y / 2.0f, HUDFont, Fntsizz);

						float XPoss = (SD.X / 16 * 8 - SD.X / 16 * 10 / 2) + SD.X / 16 * 10 / 6 - IconSizeR.X / 2.0f;
						DrawTexture(Achievements, XPoss + IconSizeR.X * 0.5f, IconYPos, (float&)IconSizeR.X, (float&)IconSizeR.Y, AchievUVx, AchievUVy, 0.25f, 0.25f);
						if (!bNewLevUnlocked)
						{
							AddHitBox(FVector2D(XPoss + IconSizeR.X * 0.5f, IconYPos), FVector2D(IconSizeR.X, IconSizeR.Y), "AchEnlarge", true, 2);
						}
					}
				}
				if (bNewLevUnlocked) ///this is for showing "new tip unlocked" " Zanimivost Odklenjena"
				{
					if (bModeUnlocked) // if we unlocked new mode
					{
						AddHitBox(FVector2D(0.0f, 0.0f), SD, "NewLevelHitBox", false, 1); //empty hit box so we dont click anything in the level
						//	FVector2D BoxSize = FVector2D(SD.X / 2, SD.X / 8);
						FVector2D BoxSize = FVector2D(SD.X / 2, SD.X / 4);
						FVector2D PicSize = FVector2D(SD.X / 4, SD.X / 4 / 4 * 3);
						//DrawTexture(GreenLayer, SD.X/2 - , BoxSize.Y, BoxSize.X * 0.9f, BoxSize.Y, 0.0f, 0.25f, 1.0f, 0.75f);
						//AddHitBox(FVector2D(SD.X / 4 + BoxSize.X * 0.05f, SD.Y / 2 - SD.X / 16), FVector2D(BoxSize.X* 0.9f, BoxSize.Y), "LevUnlClickd", true, 1);
						//AddHitBox(FVector2D(float(SD.X / 4), float(SD.X / 8)), BoxTexSize, "Classic", false);
						//DrawTexture(GreenLayer, SD.X / 2 - SD.X / 8, SD.Y / 2 - SD.X / 16 * 1.5f, SD.X / 4, SD.X / 16 * 1.5f, 0.0f, 0.0f, 1.0f, 0.75f);
						DrawTexture(GreenLayer, SD.X / 4, SD.Y / 2 - SD.X / 8, BoxSize.X, BoxSize.Y, 0.0f, 0.25f, 1.0f, 0.75f);
						float XCoord = 0.5f;
						float YCoord = 0.25f;
						if (bTeleportedWizardsUnlocked == false)
						{
							XCoord = 0.5f;
							YCoord = 0.625f;
						}
						else if (bWizardsUnlocked == false)
						{
							XCoord = 0.0f;
							YCoord = 0.625f;
						}
						/*else
						{
						XCoord = 0.5f;
						YCoord = 0.25f;
						}*/
						DrawTexture(LevelSelectFrontMenu, SD.X / 2 - PicSize.X / 2, SD.Y / 2 - PicSize.Y / 2, PicSize.X, PicSize.Y, XCoord, YCoord, 0.5f, 0.375f);
						AddHitBox(FVector2D(SD.X / 4, SD.Y / 2 - SD.X / 8), BoxSize, "LevUnlClickd", true, 1);
						if (bDrawLock)
						{
							DrawTexture(LockTexture, SD.X / 2 - PicSize.Y / 2, SD.Y / 2 - PicSize.Y / 2.25f, PicSize.Y, PicSize.Y, 0.0f, 0.0f, 1.0f, 1.0f);
						}
						//DrawTexture(LevelSelectFrontMenu , SD.X / 2 - SD.X / 8, SD.Y/2 - SD.X / 16 * 1.5f, SD.X / 4, SD.X / 4 * 3, 0.0f, 0.0f, 1.0f, 0.75f);
					}
					else
					{
						AddHitBox(FVector2D(0.0f, 0.0f), SD, "NewLevelHitBox", false, 1); //empty hit box so we dont click anything in the level
						FVector2D BoxSize = FVector2D(SD.X / 2, SD.X / 8);
						//DrawTexture(GreenLayer, SD.X / 4 + BoxSize.X * 0.05f, SD.Y / 2 - SD.X / 16, BoxSize.X * 0.9f, BoxSize.Y, 0.0f, 0.0f, 1.0f, 0.23f);
						DrawTexture(WideButton, SD.X / 4 + BoxSize.X * 0.05f, SD.Y / 2 - SD.X / 16, BoxSize.X * 0.9f, BoxSize.Y, 0.0f, 0.0f, 1.0f, 1.0f);
						AddHitBox(FVector2D(SD.X / 8, SD.X / 12), FVector2D(6 * SD.X / 8, SD.X / 2 - SD.X / 8), "LevUnlClickd", true, 2);
						//AddHitBox(FVector2D(SD.X / 4 + BoxSize.X * 0.05f, SD.Y / 2 - SD.X / 16), FVector2D(BoxSize.X* 0.9f, BoxSize.Y), "LevUnlClickd", true, 1);
						float Fntsizz = 1.0f;
						FString strring = ScreenTexts[9];
						for (int32 i = 0; i < 100; i++)
						{
							GetTextSize(strring, (float&)GameWonTextSize.X, (float&)GameWonTextSize.Y, HUDFont, Fntsizz);
							if (GameWonTextSize.X < BoxSize.X * 0.65f)
							{
								Fntsizz += 0.01f;
							}
							else
							{
								break;
							}
						}
						for (int32 i = 0; i < 100; i++)
						{
							GetTextSize(strring, (float&)GameWonTextSize.X, (float&)GameWonTextSize.Y, HUDFont, Fntsizz);
							if (GameWonTextSize.X > BoxSize.X * 0.80f)
							{
								Fntsizz -= 0.01f;
							}
							else
							{
								break;
							}
						}
						DrawText(strring, FLinearColor(0.03f, 0.03f, 0.03f), (SD.X - GameWonTextSize.X) / 2.0f, SD.Y / 2 - GameWonTextSize.Y / 2, HUDFont, Fntsizz);
					}
				}
			}
		}
	}	
}
void AGameplayHUD::EnableClick()
{
	bCanClick = true;
}



void AGameplayHUD::NotifyHitBoxClick(FName BoxName)
{
	if (bCanClick)
	{
		//AJumpyFrogsGameModeBase* GameModeReference = (AJumpyFrogsGameModeBase*)GetWorld()->GetAuthGameMode();
		//UndoFrGgAnlytcs::]RecordGoogleEvent("ClicksAndTouches", "HitboxName: " + BoxName.ToString(), BoxName.ToString(), GameModeReference->CurrentLevel);
		bCanClick = false;
		FTimerHandle clkrst;
		GetWorld()->GetTimerManager().SetTimer(clkrst, this, &AGameplayHUD::EnableClick, 0.11f, false);
		//PlayClickSound(); //TODO: play sound
		if (CurrentScreen == EGameplayScreen::Playing)
		{
			//uncomment31fs:GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red, TEXT("bDrawHudIcons is true , any buttons pressed or just an error?"));
			if (BoxName == FName("Pause"))
			{
				if (UObject* GM = (UObject*)GetWorld()->GetAuthGameMode())
				{
					if (GM->Implements<UGameplayGameModeInterface>())
					{
						UE_LOG(LogTemp, Warning, TEXT("Disable Input aka remove MappingContext"));
						IGameplayGameModeInterface::Execute_DisableInput(GM, true);
					}
				}
				CurrentScreen = EGameplayScreen::Paused;
			}
		}
		else if (CurrentScreen == EGameplayScreen::Paused)
		{
			//uncomment31fs:GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red, TEXT("bDrawPauseMenu is true!?"));
			if (BoxName == FName("HomeMenu"))
			{
				LoadMainMenuMap();
			}
			else if (BoxName == FName("Restart"))
			{
				UE_LOG(LogTemp, Warning, TEXT("Restart Level"));
				LoadGameplayMap();
			}
			else if (BoxName == FName("Continue"))
			{
				if (UObject* GM = (UObject*)GetWorld()->GetAuthGameMode())
				{
					if (GM->Implements<UGameplayGameModeInterface>())
					{
						UE_LOG(LogTemp, Warning, TEXT("Disable Input aka remove MappingContext"));
						IGameplayGameModeInterface::Execute_DisableInput(GM, false);
					}
				}
				CurrentScreen = EGameplayScreen::Playing;
			}
			/*else if (BoxName == FName("LevelSelect"))
			{
				bDraw4LevelsType = true;
				bDrawPauseMenu = false;
				bLevelsFromPause = true;
			}*/
			else if (BoxName == FName("NextLevel"))
			{
				UE_LOG(LogTemp, Warning, TEXT("Load NextLevel"));
				if (UObject* GI = (UObject*)GetWorld()->GetGameInstance())
				{
					if (GI->Implements<UJumpyFrogsGameInstanceInterface>())
					{
						int32 CurrentLevel = IJumpyFrogsGameInstanceInterface::Execute_GetCurrentLevel(GI);
						IJumpyFrogsGameInstanceInterface::Execute_SetCurrentLevel(GI, ++CurrentLevel);
						LoadGameplayMap();
					}
				}
			}
		}
		else if (CurrentScreen == EGameplayScreen::GameOver)
		{
			//CurrentScreen = EGameplayScreen::Playing;
		}
		else if (CurrentScreen == EGameplayScreen::GameWon)
		{
			//CurrentScreen = EGameplayScreen::Playing;
		}
	}
}


void AGameplayHUD::LoadMainMenuMap()
{
	if (UObject* GM = (UObject*)GetWorld()->GetAuthGameMode())
	{
		if (GM->Implements<UGameplayGameModeInterface>())
		{
			UE_LOG(LogTemp, Warning, TEXT("LOAD MainMenuMap!"));
			IGameplayGameModeInterface::Execute_LoadMainMenu(GM);
		}
	}	
}
void AGameplayHUD::LoadGameplayMap()
{
	if (UObject* GM = (UObject*)GetWorld()->GetAuthGameMode())
	{
		if (GM->Implements<UGameplayGameModeInterface>())
		{
			IGameplayGameModeInterface::Execute_LoadMap(GM);
		}
	}
}
//void AGameplayHUD::TurnSoundOnOff()
//{
//	/*AJumpyFrogsGameMode* GameModeReference = (AJumpyFrogsGameModeBase*)GetWorld()->GetAuthGameMode();
//	
//	if (bSoundOn)
//	{
//		GameModeReference->PondAudioComponent->Stop();
//	}
//	else
//	{
//		GameModeReference->PondAudioComponent->Play(0.0f);
//	}
//	if (UObject* GM = (UObject*)GetWorld()->GetAuthGameMode())
//	{
//		if (GM->Implements<UGameplayGameModeInterface>())
//		{
//			IGameplayGameModeInterface::Execute_LoadLevel(GM, CurrentLevel);
//			UE_LOG(LogTemp, Warning, TEXT("LOAD LEVEL: %s"), *FString::FromInt(CurrentLevel));
//		}
//	}*/
//	UJumpyFrogsGameInstance* GameInstanceReference = (UJumpyFrogsGameInstance*)GetWorld()->GetGameInstance();
//	bSoundOn = !bSoundOn;
//}


//
//void AGameplayHUD::LoadScreenTexts()
//{
//	UJumpyFrogsGameInstance* GI = (UJumpyFrogsGameInstance*)GetWorld()->GetGameInstance();
//	if (!GI)
//	{
//		return;
//	}
//	uint8 SelLang = GI->GetLanguage();
//
//	TArray<FScreenTextData*> ScrTextsList;
//
//	ScreenTextDataTable->GetAllRows<FScreenTextData>("Some Debug Message String if Fails", ScrTextsList);
//
//	ScreenTexts.Reset();
//	ScreenTexts.Add(ScrTextsList[SelLang]->LevelStr);
//	ScreenTexts.Add(ScrTextsList[SelLang]->FailedStr);
//	ScreenTexts.Add(ScrTextsList[SelLang]->CompleteStr);
//	ScreenTexts.Add(ScrTextsList[SelLang]->UnlockedStr);
//	ScreenTexts.Add(ScrTextsList[SelLang]->LevScoreStr);
//	ScreenTexts.Add(ScrTextsList[SelLang]->TimeBonStr);
//	ScreenTexts.Add(ScrTextsList[SelLang]->TotScoreStr);
//	ScreenTexts.Add(ScrTextsList[SelLang]->RatingStr);
//	ScreenTexts.Add(ScrTextsList[SelLang]->AchUnlockStr);
//	ScreenTexts.Add(ScrTextsList[SelLang]->TipUnlockStr);
//	ScreenTexts.Add(ScrTextsList[SelLang]->ResetStr);
//	ScreenTexts.Add(ScrTextsList[SelLang]->SureStr);
//	ScreenTexts.Add(ScrTextsList[SelLang]->BuyStr);
//	ScreenTexts.Add(ScrTextsList[SelLang]->Buy2Str);
//	ScreenTexts.Add(ScrTextsList[SelLang]->Buy3Str);
//	ScreenTexts.Add(ScrTextsList[SelLang]->BuyConfirm);
//	ScreenTexts.Add(ScrTextsList[SelLang]->BuyConfirm2);
//	ScreenTexts.Add(ScrTextsList[SelLang]->BuyConfirm3);
//	ScreenTexts.Add(ScrTextsList[SelLang]->RestorePurch);
//	ScreenTexts.Add(ScrTextsList[SelLang]->RestorePurch2);
//	ScreenTexts.Add(ScrTextsList[SelLang]->RestorePurch3);
//	ScreenTexts.Add(ScrTextsList[SelLang]->Price);
//	ScreenTexts.Add(ScrTextsList[SelLang]->Thanks);
//	ScreenTexts.Add(ScrTextsList[SelLang]->Failed);
//	ScreenTexts.Add(ScrTextsList[SelLang]->Failed2);
//	ScreenTexts.Add(ScrTextsList[SelLang]->Failed3);
//	ScreenTexts.Add(ScrTextsList[SelLang]->Restored);
//	ScreenTexts.Add(ScrTextsList[SelLang]->Wait);
//	ScreenTexts.Add(ScrTextsList[SelLang]->Askios);
//	ScreenTexts.Add(ScrTextsList[SelLang]->AskAndroid);
//
//	TArray<FAchText*> FAchTextsList;
//	AchDT->GetAllRows<FAchText>("Some Debug Message String if Fails", FAchTextsList);
//	AchievTexts.Reset();
//	AchievTexts.Add(FAchTextsList[SelLang]->First);
//	AchievTexts.Add(FAchTextsList[SelLang]->Second);
//	AchievTexts.Add(FAchTextsList[SelLang]->Third);
//	AchievTexts.Add(FAchTextsList[SelLang]->Fourth);
//	AchievTexts.Add(FAchTextsList[SelLang]->Fifth);
//	AchievTexts.Add(FAchTextsList[SelLang]->Sixth);
//	AchievTexts.Add(FAchTextsList[SelLang]->Seven);
//	AchievTexts.Add(FAchTextsList[SelLang]->Eight);
//	AchievTexts.Add(FAchTextsList[SelLang]->Nine);
//	AchievTexts.Add(FAchTextsList[SelLang]->Ten);
//	AchievTexts.Add(FAchTextsList[SelLang]->Eleven);
//	AchievTexts.Add(FAchTextsList[SelLang]->Twelwe);
//	AchievTexts.Add(FAchTextsList[SelLang]->Thirteen);
//	AchievTexts.Add(FAchTextsList[SelLang]->Fourteen);
//	AchievTexts.Add(FAchTextsList[SelLang]->Fifteen);
//	AchievTexts.Add(FAchTextsList[SelLang]->Sixteen);
//}

//void AGameplayHUD::StartGame(uint8 InCurrentLevel)
//{
//	bStartMenu = false;
//	bDrawHudIcons = true;
//	CurrentLevel = InCurrentLevel;
//}
//
//void AGameplayHUD::LoadTextsAtStart()
//{
//	HUDFont = SelLang == 3 || SelLang == 4 ? ChineseFont : JFont;
//	LoadRatingLimits();
//	LoadScrOff();
//	//class UJumpyFrogsGameInstance* GameInstanceReference = (UJumpyFrogsGameInstance*)GetWorld()->GetGameInstance();
//	//LoadScreenTexts(GameInstanceReference->SelLang);
//
//	if (UObject* GM = (UObject*)GetWorld()->GetAuthGameMode())
//	{
//		if (GM->Implements<UGameplayGameModeInterface>())
//		{
//			UnlockedArray = IGameplayGameModeInterface::Execute_GetUnlockedArray(GM);
//			HighScoreArray = IGameplayGameModeInterface::Execute_GetHighScoreArray(GM);
//			//PlayTime = IGameplayGameModeInterface::Execute_GetPlayTime(GM);
//			//CurrentLevel = IGameplayGameModeInterface::Execute_GetCurrentLevel(GM);
//			Score = IGameplayGameModeInterface::Execute_GetScore(GM);
//			//TimeBonus = IGameplayGameModeInterface::Execute_GetTimeBonus(GM);
//
//			bBlockClicks = IGameplayGameModeInterface::Execute_GetBlockClicks(GM);
//			bAchievementUnlocked = IGameplayGameModeInterface::Execute_GetAchievementUnlocked(GM);
//			bNewLevUnlocked = IGameplayGameModeInterface::Execute_GetNewLevUnlocked(GM);
//			AchIndex = IGameplayGameModeInterface::Execute_GetAchIndex(GM);
//
//			//UJumpyFrogsGameInstance* GameInstanceReference = Cast<UJumpyFrogsGameInstance>(GetWorld()->GetGameInstance());
//			//const int32 SelLang = SelLang;
//		}
//	}
//}
void AGameplayHUD::LoadRatingLimits()
{
	//HS2StarsLimitArray.Reset();
	//HS3StarsLimitArray.Reset();
	//GameModeReference->TimeLimitsArray.Reset();
	if (UObject* GI = (UObject*)GetWorld()->GetGameInstance())
	{
		if (GI->Implements<UJumpyFrogsGameInstanceInterface>())
		{
			const int32 Level = IJumpyFrogsGameInstanceInterface::Execute_GetCurrentLevel(GI);

			TArray<FRatingLimitsDT*> RatingLimitsList;

			RatingStarsDT->GetAllRows<FRatingLimitsDT>("Rating stars Data Table failed loading...", RatingLimitsList);
			//uint16 Max = RatingLimitsList.Num();
			if (RatingLimitsList.IsValidIndex(Level))
			{
				TwoStarsLimit = RatingLimitsList[Level]->TwoStars;
				ThreeStarsLimit = RatingLimitsList[Level]->ThreeStars;
			}
		
			//for (uint16 i = 0; i < Max; i++)
			//{
			//	HS2StarsLimitArray.Add(RatingLimitsList[i]->TwoStars);
			//	HS3StarsLimitArray.Add(RatingLimitsList[i]->ThreeStars);
			//	//GameModeReference->TimeLimitsArray.Add(RatingLimitsList[i]->TimeLimit);
			//}
		}
	}
}


void AGameplayHUD::BeginPlay()
{
	Super::BeginPlay();
	if (UObject* GI = (UObject*)GetWorld()->GetGameInstance())
	{
		if (GI->Implements<UJumpyFrogsGameInstanceInterface>())
		{
			int32 CurrentLevel = IJumpyFrogsGameInstanceInterface::Execute_GetCurrentLevel(GI);
			HighScore = IJumpyFrogsGameInstanceInterface::Execute_GetLevelHighScore(GI, CurrentLevel);
			bIsNextLevelUnlocked = IJumpyFrogsGameInstanceInterface::Execute_IsLevelUnlocked(GI, CurrentLevel+1);
			//bTeleportersUnlocked = IJumpyFrogsGameInstanceInterface::Execute_IsLevelUnlocked(GI, 101);
			bWizardsUnlocked = IJumpyFrogsGameInstanceInterface::Execute_IsLevelUnlocked(GI, 201);
			bTeleportedWizardsUnlocked = IJumpyFrogsGameInstanceInterface::Execute_IsLevelUnlocked(GI, 301);
		}
	}

	//RandomizeButtonColors();

	

	//class AJumpyFrogsGameModeBase* GameModeReference = (AJumpyFrogsGameModeBase*)GetWorld()->GetAuthGameMode();
	//class UJumpyFrogsGameInstance* GameInstanceReference = (UJumpyFrogsGameInstance*)GetWorld()->GetGameInstance();
	//GameModeReference = (AJumpyFrogsGameModeBase*)GetWorld()->GetAuthGameMode();
	//GameInstanceReference = (UJumpyFrogsGameInstance*)GetWorld()->GetGameInstance();

	//UGameInstance* World = GetGameInstance();

	/*bShowStartCountdown = GameInstanceReference->bShowStartCountdown;
	bDrawAIActive = GameInstanceReference->bDrawAIActive;
	bDrawAIMenu = GameInstanceReference->bDrawAIMenu;
	bDrawAiSolver = GameInstanceReference->bDrawAiSolver;
	bDrawAiSolverMenu = GameInstanceReference->bDrawAiSolverMenu;
	bDrawHudIcons = GameInstanceReference->bDrawHudIcons;
	bStartMenu = GameInstanceReference->bStartMenu;
	IsSaveProgressOn = GameInstanceReference->IsSaveProgressOn;
	bTransitionHitBox = GameInstanceReference->bTransitionHitBox;*/

	//if (!GameInstanceReference->bFirstMapLoad)
	//{
	//	//CheckIfCameraChanges();

	//	FTimerHandle smss;
	//	GetWorld()->GetTimerManager().SetTimer(smss, this, &AGameplayHUD::CheckIfCameraChanges, 0.1f, false);
	//}
	/*FTimerHandle LoadTextsAtStartTimer;
	GetWorld()->GetTimerManager().SetTimer(LoadTextsAtStartTimer, this, &AGameplayHUD::LoadTextsAtStart, 0.4f, false);*/
	
}
void AGameplayHUD::RandomizeButtonColors()
{
	// Shuffle
	for (int32 i = Buttons.Num() - 1; i > 0; --i)
	{
		int32 j = FMath::RandRange(0, i);
		Buttons.Swap(i, j);
	}
	//Buttons.Empty();
	//for (int32 i = 0; i < 16; i++)
	//{
	//	uint8 RandNumber = FMath::RandRange(0, 15);
	//	if (RandNumber  != PreviousNumber)
	//	{
	//		RandomizedArray.Add(RandNumber);
	//	}
	//	FVector2D NewColor;
	//	while (FVector2D NewColor GetRandomColor() != Buttons[Buttons.Num() - 1])
	//	{

	//	}
	//	Buttons.Add(GetRandomColor());
	//}
}
FVector2D AGameplayHUD::GetRandomColor()
{
	FVector2D TextCoord = FVector2D::ZeroVector;
	uint8 RandNumber = FMath::RandRange(0, 15);
	uint8 Sector = RandNumber+1 % 4;
	switch (Sector)
	{
		case 1: TextCoord.X = 0.f; break;
		case 2: TextCoord.X = 0.25f; break;
		case 3: TextCoord.X = 0.5f; break;
		case 0: TextCoord.X = 0.75f; break;

	}
	Sector = RandNumber  / 4;
	switch (Sector)
	{
		case 0: TextCoord.Y = 0.f; break;
		case 1: TextCoord.Y = 0.25f; break;
		case 2: TextCoord.Y = 0.5f; break;
		case 3: TextCoord.Y = 0.75f; break;
	}
	return TextCoord;
}




