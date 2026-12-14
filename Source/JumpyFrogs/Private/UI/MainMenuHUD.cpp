// Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.


#include "UI/MainMenuHUD.h"
#include "Controllers/MainMenuPlayerController.h"
#include "Engine/Canvas.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/World.h"
#include "Engine/Texture2D.h"
#include "Interfaces/MenuGameModeInterface.h"
#include "SharedData.h"
#include "TimerManager.h"
#include "Engine/Engine.h"

#include "Blueprint/UserWidget.h"
#include "UI/SFrogFacts.h"

#include "GameInstances/JumpyFrogsGameInstance.h"
//#include "GameInstances/JumpyFrogsGameInstance.h"

AMainMenuHUD::AMainMenuHUD()
{
	Buttons = {
		FVector2D(0.f, 0.f),
		FVector2D(0.f, 0.25f),
		FVector2D(0.f, 0.5f),
		FVector2D(0.f, 0.75f),
		FVector2D(0.25f, 0.f),
		FVector2D(0.25f, 0.25f),
		FVector2D(0.25f, 0.5f),
		FVector2D(0.25f, 0.75f),
		FVector2D(0.5f, 0.f),
		FVector2D(0.5f, 0.25f),
		FVector2D(0.5f, 0.5f),
		FVector2D(0.5f, 0.75f),
		FVector2D(0.75f, 0.f),
		FVector2D(0.75f, 0.25f),
		FVector2D(0.75f, 0.5f),
		FVector2D(0.75f, 0.75f),
	};

    struct FConstructorStatics
    {
        //ConstructorHelpers::FObjectFinder<UTexture2D> MainMenuTexture_Obj;
		// --- DataTables ---
		ConstructorHelpers::FObjectFinder<UDataTable> RatingStarsDT_Obj;
		ConstructorHelpers::FObjectFinder<UDataTable> LibDataTable_Obj;
		ConstructorHelpers::FObjectFinder<UDataTable> LibDataTableSlovenian_Obj;
		ConstructorHelpers::FObjectFinder<UDataTable> LibDataTableChinese_Obj;
		ConstructorHelpers::FObjectFinder<UDataTable> LibDataTableTrChinese_Obj;
		ConstructorHelpers::FObjectFinder<UDataTable> ScreenTextDataTable_Obj;
		ConstructorHelpers::FObjectFinder<UDataTable> AchDT_Obj;

		// --- Fonts ---
		ConstructorHelpers::FObjectFinder<UFont> JFont_Obj;
		ConstructorHelpers::FObjectFinder<UFont> ChineseFont_Obj;

		// --- Textures ---
		
		ConstructorHelpers::FObjectFinder<UTexture2D> Achievements_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> Stars_Obj;
		//ConstructorHelpers::FObjectFinder<UTexture2D> ScreenShot_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> ChinaLangSel_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> CreditsText_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> HUDbuttons1_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> HUDbuttons1b_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> HUDbuttons2_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> HUDbuttonsBuy_Obj;
		ConstructorHelpers::FObjectFinder<UTexture2D> Arrows_Obj;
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


        FConstructorStatics()
			: RatingStarsDT_Obj(TEXT("/Game/DataTables/RatingStarsDT"))
			, LibDataTable_Obj(TEXT("/Game/DataTables/LibraryDataTable"))
			, LibDataTableSlovenian_Obj(TEXT("/Game/DataTables/SlovenianLibDT"))
			, LibDataTableChinese_Obj(TEXT("/Game/DataTables/Chinese_LibDT"))
			, LibDataTableTrChinese_Obj(TEXT("/Game/DataTables/TraditionalChinese_LibDT"))
			, ScreenTextDataTable_Obj(TEXT("/Game/DataTables/ScreenTextDataTable"))
			, AchDT_Obj(TEXT("/Game/DataTables/AchDataTable"))

			, JFont_Obj(TEXT("/Game/UI/JFont_Font"))
			, ChineseFont_Obj(TEXT("/Game/UI/DroidSansFallback_Font"))

			, Achievements_Obj(TEXT("/Game/UI/Textures/Achievements.Achievements"))
			, Stars_Obj(TEXT("/Game/UI/Textures/Stars.Stars"))
			//, ScreenShot_Obj(TEXT("/Game/UI/test.test"))
			, ChinaLangSel_Obj(TEXT("/Game/UI/Textures/ChineseLangSel.ChineseLangSel"))
			, CreditsText_Obj(TEXT("/Game/UI/Textures/CreditsText.CreditsText"))
			, HUDbuttons1_Obj(TEXT("/Game/UI/Textures/Buttons1.Buttons1"))

			, HUDbuttons1b_Obj(TEXT("/Game/UI/Textures/Buttons1b.Buttons1b"))
			, HUDbuttons2_Obj(TEXT("/Game/UI/Textures/Buttons2.Buttons2"))
			, HUDbuttonsBuy_Obj(TEXT("/Game/UI/Textures/ButtonsBuy.ButtonsBuy"))
			, Arrows_Obj(TEXT("/Game/UI/Textures/Arrows.Arrows"))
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
	LibDataTable = ConstructorStatics.LibDataTable_Obj.Object;
	LibDataTableSlovenian = ConstructorStatics.LibDataTableSlovenian_Obj.Object;
	LibDataTableChinese = ConstructorStatics.LibDataTableChinese_Obj.Object;
	LibDataTableTrChinese = ConstructorStatics.LibDataTableTrChinese_Obj.Object;
	ScreenTextDataTable = ConstructorStatics.ScreenTextDataTable_Obj.Object;
	AchDT = ConstructorStatics.AchDT_Obj.Object;

	JFont = ConstructorStatics.JFont_Obj.Object;
	ChineseFont = ConstructorStatics.ChineseFont_Obj.Object;

	Achievements = ConstructorStatics.Achievements_Obj.Object;
	Stars = ConstructorStatics.Stars_Obj.Object;
	//ScreenShot = ConstructorStatics.ScreenShot_Obj.Object;
	ChinaLangSel = ConstructorStatics.ChinaLangSel_Obj.Object;
	CreditsText = ConstructorStatics.CreditsText_Obj.Object;
	Buttons1 = ConstructorStatics.HUDbuttons1_Obj.Object;
	//HUDbuttons1b = ConstructorStatics.HUDbuttons1b_Obj.Object;
	Buttons2 = ConstructorStatics.HUDbuttons2_Obj.Object;
	//HUDbuttonsBuy = ConstructorStatics.HUDbuttonsBuy_Obj.Object;
	Arrows = ConstructorStatics.Arrows_Obj.Object;
	GreenLayer = ConstructorStatics.GreenLayer_Obj.Object;
	WideButton = ConstructorStatics.WideButton_Obj.Object;
	LevelSelectFrontMenu = ConstructorStatics.LevelSelectFrontMenu_Obj.Object;
	LockTexture = ConstructorStatics.LockTexture_Obj.Object;
	PlayLevelMenu_1 = ConstructorStatics.PlayLevelMenu_1_Obj.Object;
	PlayLevelMenu_2 = ConstructorStatics.PlayLevelMenu_2_Obj.Object;
	PlayLevelMenu_3 = ConstructorStatics.PlayLevelMenu_3_Obj.Object;
	PlayLevelMenu_4 = ConstructorStatics.PlayLevelMenu_4_Obj.Object;

	Flags = ConstructorStatics.Flags_Obj.Object;
	ButtonColors = ConstructorStatics.ButtonColors_Obj.Object;

}

void AMainMenuHUD::BeginPlay()
{
	Super::BeginPlay();
	FTimerHandle LoadTextsAtStartTimer;
	GetWorld()->GetTimerManager().SetTimer(LoadTextsAtStartTimer, this, &AMainMenuHUD::LoadTextsAtStart, 0.4f, false);

}
void AMainMenuHUD::DrawHUD()
{
    Super::DrawHUD();

	FVector2D SD = FVector2D(Canvas->SizeX, Canvas->SizeY);
	float IconSize = SD.X / 12;
	FVector2D IconHitBox = FVector2D(IconSize, IconSize);
	
	FVector2D BoxTexSize = FVector2D(SD.X / 16 * 10 / 6, SD.X / 16 * 10 / 6);

	UJumpyFrogsGameInstance* GI = Cast<UJumpyFrogsGameInstance>(GetWorld()->GetGameInstance());
	if (!GI) return;
	
	//AddHitBox(FVector2D(0.0f, 0.0f), SD, "EmptyHitBox", false); //empty hit box so we dont click anything in the level

#pragma region StartMenu
	if (CurrentScreen == EJumpyFrogsDrawScreen::StartMenu)
	{
		DrawTexture(ButtonColors, 0.0f, (SD.Y - BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, Buttons[0].X, Buttons[0].Y, 0.25f, 0.25f);
		DrawTexture(Buttons1, 0.0f, (SD.Y - BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, 0.25f, 0.25f, 0.25f, 0.25f);
		AddHitBox(FVector2D(0.0f, (SD.Y - BoxTexSize.X)), BoxTexSize, "SwissKnife", false);
		if (bSwissKnife)
		{
			DrawTexture(ButtonColors, 0.0f, (SD.Y - 2 * BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, Buttons[1].X, Buttons[2].Y, 0.25f, 0.25f);
			DrawTexture(Buttons1, 0.0f, (SD.Y - 2 * BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, 0.5f, 0.5f, 0.25f, 0.25f);
			AddHitBox(FVector2D(0.0f, (SD.Y - 2 * BoxTexSize.X)), BoxTexSize, "Credits", false);

			DrawTexture(ButtonColors, BoxTexSize.X, (SD.Y - 2 * BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, Buttons[3].X, Buttons[3].Y, 0.25f, 0.25f);
			DrawTexture(Buttons1, BoxTexSize.X, (SD.Y - 2 * BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, 0.75f, 0.5f, 0.25f, 0.25f);
			AddHitBox(FVector2D(BoxTexSize.X, (SD.Y - 2 * BoxTexSize.X)), BoxTexSize, "ResetGame", false);

			if (PLATFORM_ANDROID)
			{
				//DrawTexture(HUDbuttonsBuy, 0.0f, (SD.Y - 3 * BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, 0.5f, 0.5f, 0.5f, 0.5f);
				DrawTexture(ButtonColors, 0.0f, (SD.Y - 3 * BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, Buttons[4].X, Buttons[4].Y, 0.25f, 0.25f);
				DrawTexture(Buttons1, 0.0f, (SD.Y - 3 * BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, 0.25f, 0.75f, 0.25f, 0.25f);
			}
			else
			{
				//DrawTexture(HUDbuttonsBuy, 0.0f, (SD.Y - 3 * BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, 0.0f, 0.5f, 0.5f, 0.5f);
				DrawTexture(ButtonColors, 0.0f, (SD.Y - 3 * BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, Buttons[5].X, Buttons[5].Y, 0.25f, 0.25f);
				DrawTexture(Buttons1, 0.0f, (SD.Y - 3 * BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, 0.0f, 0.75f, 0.25f, 0.25f);
			}
			AddHitBox(FVector2D(0.0f, (SD.Y - 3 * BoxTexSize.X)), BoxTexSize, "AskUser", false);

			FVector2D FlagSize = BoxTexSize;
			FlagSize.Y = FlagSize.X * 0.66666667f;
			if (Flags)
			{
				DrawTexture(Flags, BoxTexSize.X * 2.f + FlagSize.X * 0.15f, SD.Y - BoxTexSize.Y * 0.5f - FlagSize.Y * 0.5f, FlagSize.X, FlagSize.Y, FlagUVPos.X, FlagUVPos.Y, 0.25f, 0.67f);
			}
			AddHitBox(FVector2D(BoxTexSize.X * 2.f + FlagSize.X * 0.15f, SD.Y - BoxTexSize.Y * 0.5f - FlagSize.Y * 0.5f), FlagSize, "Language", false);

			DrawTexture(ButtonColors, BoxTexSize.X, (SD.Y - BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, Buttons[6].X, Buttons[6].Y, 0.25f, 0.25f);
			DrawTexture(Buttons1, BoxTexSize.X, (SD.Y - BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, 0.5f, 0.75f, 0.25f, 0.25f);
			if (!bSoundOn)
			{
				DrawTexture(Buttons1, BoxTexSize.X, (SD.Y - BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, 0.75f, 0.75f, 0.25f, 0.25f);
			}
			AddHitBox(FVector2D(BoxTexSize.X, (SD.Y - BoxTexSize.X)), BoxTexSize, "SoundOnOff", false);
		}
		//social media buttons.............
		if (bSocialMedia)
		{
			DrawTexture(ButtonColors, SD.X - BoxTexSize.X, (SD.Y - BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, Buttons[8].X, Buttons[8].Y, 0.25f, 0.25f);
			DrawTexture(Buttons1, SD.X - BoxTexSize.X, (SD.Y - BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, 0.0f, 0.75f, 0.25f, -0.25f);
			AddHitBox(FVector2D(SD.X - BoxTexSize.X, (SD.Y - BoxTexSize.X)), BoxTexSize, "SocialMedia", false);

			DrawTexture(ButtonColors, SD.X - BoxTexSize.X, (SD.Y - 2 * BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, Buttons[9].X, Buttons[9].Y, 0.25f, 0.25f);
			DrawTexture(Buttons2, SD.X - BoxTexSize.X, (SD.Y - 2 * BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, 0.0f, 0.5f, 0.25f, 0.25f);
			AddHitBox(FVector2D(SD.X - BoxTexSize.X, (SD.Y - 2 * BoxTexSize.X)), BoxTexSize, "Facebook", false);
			//}


			DrawTexture(ButtonColors, SD.X - BoxTexSize.X, (SD.Y - 3 * BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, Buttons[10].X, Buttons[10].Y, 0.25f, 0.25f);
			DrawTexture(Buttons2, SD.X - BoxTexSize.X, (SD.Y - 3 * BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, 0.75f, 0.25f, 0.25f, 0.25f);
			AddHitBox(FVector2D(SD.X - BoxTexSize.X, (SD.Y - 3 * BoxTexSize.X)), BoxTexSize, "Tweeter", false);

			DrawTexture(ButtonColors, SD.X - BoxTexSize.X, (SD.Y - 4 * BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, Buttons[11].X, Buttons[11].Y, 0.25f, 0.25f);
			DrawTexture(Buttons2, SD.X - BoxTexSize.X, (SD.Y - 4 * BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, 0.25f, 0.5f, 0.25f, 0.25f);
			AddHitBox(FVector2D(SD.X - BoxTexSize.X, (SD.Y - 4 * BoxTexSize.X)), BoxTexSize, "Instagram", false);

			DrawTexture(ButtonColors, SD.X - BoxTexSize.X, (SD.Y - 5 * BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, Buttons[12].X, Buttons[12].Y, 0.25f, 0.25f);
			DrawTexture(Buttons2, SD.X - BoxTexSize.X, (SD.Y - 5 * BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, 0.0f, 0.0f, 0.25f, 0.25f);
			AddHitBox(FVector2D(SD.X - BoxTexSize.X, (SD.Y - 5 * BoxTexSize.X)), BoxTexSize, "Youtube", false);

			/*	DrawTexture(Buttons2, SD.X - BoxTexSize.X, (SD.Y - 5*BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, 0.25f, 0.25f, 0.25f, 0.25f);
			AddHitBox(FVector2D(SD.X - BoxTexSize.X, (SD.Y - 5*BoxTexSize.X)), BoxTexSize, "Origami", false);*/

		}
		else
		{
			DrawTexture(ButtonColors, SD.X - BoxTexSize.X, (SD.Y - BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, Buttons[8].X, Buttons[8].Y, 0.25f, 0.25f);
			DrawTexture(Buttons1, SD.X - BoxTexSize.X, (SD.Y - BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, 0.0f, 0.5f, 0.25f, 0.25f);
			AddHitBox(FVector2D(SD.X - BoxTexSize.X, (SD.Y - BoxTexSize.X)), BoxTexSize, "SocialMedia", false);
		}

		//play button
		//DrawTexture(Buttons1, SD.X / 2 - SD.X * 0.0625f, SD.X * 0.25f, SD.X * 0.125f, SD.X * 0.125f, 0.5f, 0.0f, 0.5f, 0.5f);
		DrawTexture(Buttons1, SD.X / 2 - BoxTexSize.X * 0.8f, SD.Y / 2 - BoxTexSize.Y * 0.8f, BoxTexSize.X * 1.6f, BoxTexSize.X * 1.6f, 0.5f, 0.0f, 0.5f, 0.5f);
		AddHitBox(FVector2D(SD.X / 2 - BoxTexSize.X * 0.8f, SD.Y / 2 - BoxTexSize.Y * 0.8f), FVector2D(BoxTexSize.X * 1.6f, BoxTexSize.X * 1.6f), "Play", false);

		//Achievemnts
		DrawTexture(ButtonColors, SD.X / 2 - BoxTexSize.X * 0.5f, (SD.Y - BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, Buttons[12].X, Buttons[12].Y, 0.25f, 0.25f);
		DrawTexture(Buttons2, SD.X / 2 - BoxTexSize.X * 0.5f, (SD.Y - BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, 0.25f, 0.25f, 0.25f, 0.25f);
		AddHitBox(FVector2D(SD.X / 2 - BoxTexSize.X / 2, (SD.Y - BoxTexSize.X)), BoxTexSize, "Library", false);
		//library
		DrawTexture(ButtonColors, SD.X / 2 - BoxTexSize.X * 1.5f, (SD.Y - BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, Buttons[14].X, Buttons[14].Y, 0.25f, 0.25f);
		DrawTexture(Buttons2, SD.X / 2 - BoxTexSize.X * 1.5f, (SD.Y - BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, 0.0f, 0.25f, 0.25f, 0.25f);
		AddHitBox(FVector2D(SD.X / 2 - BoxTexSize.X * 1.5f, (SD.Y - BoxTexSize.X)), BoxTexSize, "LeaderBoard", false);
		//leaderboard
		DrawTexture(ButtonColors, SD.X / 2 + BoxTexSize.X * 0.5f, (SD.Y - BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, Buttons[15].X, Buttons[15].Y, 0.25f, 0.25f);
		DrawTexture(Buttons2, SD.X / 2 + BoxTexSize.X * 0.5f, (SD.Y - BoxTexSize.X), BoxTexSize.X, BoxTexSize.Y, 0.5f, 0.25f, 0.25f, 0.25f);
		AddHitBox(FVector2D(SD.X / 2 + BoxTexSize.X * 0.5f, (SD.Y - BoxTexSize.X)), BoxTexSize, "Achievements", false);
	}
#pragma endregion StartMenu
#pragma region DrawLibrary
	else if (CurrentScreen == EJumpyFrogsDrawScreen::Library)
	{
		//draw library
		//AddHitBox(FVector2D(0.0f, 0.0f), SD, "EmptyHitBox", false); //empty hit box so we dont click anything in the level
		//draw library background
		DrawTexture(GreenLayer, 0.0f, SD.Y * 0.005f, SD.X, SD.Y, 0.005f, 0.25f, 0.99f, 0.75f);
		float ButtonSize = IconSize * 0.8f;
		//draw Home button
		//TODO: tuki ce das Buttons[0] za koordinate povzroci napako, nobene logike... ampk ostali gumbi spodi nizje je pa ok?
		DrawTexture(ButtonColors, IconSize * 0.25f, SD.Y * 0.8f, IconSize, IconSize, Buttons[2].X, Buttons[2].Y, 0.25f, 0.25f);
		DrawTexture(Buttons1, IconSize * 0.25f, SD.Y * 0.8f, IconSize, IconSize, 0.25f, 0.0f, 0.25f, 0.25f);
		AddHitBox(FVector2D(IconSize * 0.25f, SD.Y * 0.8f), FVector2D(IconSize, IconSize), "Close", false);

		DrawTexture(ButtonColors, IconSize * 1.75f, SD.Y * 0.8f, IconSize, IconSize, Buttons[3].X, Buttons[3].Y, 0.25f, 0.25f);
		DrawTexture(Buttons1, IconSize * 1.75f, SD.Y * 0.8f, IconSize, IconSize, 0.5f, 0.75f, 0.25f, 0.25f);
		if (!bSoundOn)
		{
			DrawTexture(Buttons1, IconSize * 1.75f, SD.Y * 0.8f, IconSize, IconSize, 0.75f, 0.75f, 0.25f, 0.25f);
		}
		AddHitBox(FVector2D(IconSize * 1.75f, SD.Y * 0.8f), FVector2D(IconSize, IconSize), "sound", false);

		//-10 
		DrawTexture(ButtonColors, IconSize * 3.25f, SD.Y * 0.8f, IconSize, IconSize, Buttons[4].X, Buttons[4].Y, 0.25f, 0.25f);
		DrawTexture(Buttons2, IconSize * 3.25f, SD.Y * 0.8f, IconSize, IconSize, 0.0f, 0.75f, 0.25f, 0.25f);
		AddHitBox(FVector2D(IconSize * 3.25f, SD.Y * 0.8f), FVector2D(IconSize, IconSize), "minusten", false);

		//+10
		DrawTexture(ButtonColors, SD.X - IconSize * 4.25f, SD.Y * 0.8f, IconSize, IconSize, Buttons[1].X, Buttons[1].Y, 0.25f, 0.25f);
		DrawTexture(Buttons2, SD.X - IconSize * 4.25f, SD.Y * 0.8f, IconSize, IconSize, 0.25f, 0.75f, 0.25f, 0.25f);
		AddHitBox(FVector2D(SD.X - IconSize * 4.25f, SD.Y * 0.8f), FVector2D(IconSize, IconSize), "plusten", false);
		//Previous Tip
		DrawTexture(ButtonColors, SD.X - IconSize * 2.75f, SD.Y * 0.8f, IconSize, IconSize, Buttons[5].X, Buttons[5].Y, 0.25f, 0.25f);
		DrawTexture(Buttons2, SD.X - IconSize * 2.75f, SD.Y * 0.8f, IconSize, IconSize, 0.75f, 0.75f, 0.25f, 0.25f);
		AddHitBox(FVector2D(SD.X - IconSize * 2.75f, SD.Y * 0.8f), FVector2D(IconSize, IconSize), "PrevTip", false);
		//load next tip
		DrawTexture(ButtonColors, SD.X - IconSize * 1.25f, SD.Y * 0.8f, IconSize, IconSize, Buttons[6].X, Buttons[6].Y, 0.25f, 0.25f);
		DrawTexture(Buttons2, SD.X - IconSize * 1.25f, SD.Y * 0.8f, IconSize, IconSize, 1.f, 0.75f, -0.25f, 0.25f);
		AddHitBox(FVector2D(SD.X - IconSize * 1.25f, SD.Y * 0.8f), FVector2D(IconSize, IconSize), "NextTip", false);
	}
#pragma endregion DrawLibrary
#pragma region DrawLevelTypes
	else if (CurrentScreen == EJumpyFrogsDrawScreen::LevelTypes)
	{
		FVector2D BackbuttonAndTextureSize = FVector2D(SD.X / 2, SD.X / 8);
		BoxTexSize = FVector2D(SD.X / 4, SD.X / 8 * 1.5f);

		//AddHitBox(FVector2D(0.0f, 0.0f), SD, "EmptyHitBox", false); //empty hit box so we dont click anything in the level

		//DrawTexture(GreenLayer, float (SD.X/4) , 0.0f , float(SD.X / 2), float(SD.X / 2), 0.0f, 0.0f, 1.0f, 1.0f);
		DrawTexture(GreenLayer, float(SD.X / 4), 0.0f, float(SD.X / 2), float(SD.X / 2), 0.0f, 0.0f, 1.0f, 1.0f);
		DrawTexture(LevelSelectFrontMenu, float(SD.X / 4), 0.0f, float(SD.X / 2), float(SD.X / 2), 0.0f, 0.0f, 1.0f, 1.0f);
		//DrawTexture(LevelSelectFrontMenu, float(SD.X / 4), float(SD.X / 8), float(SD.X / 2), float(SD.X / 8 * 3), 0.0f, 0.0f, 1.0f, 0.75f);

		//DrawTexture(GoBackArrow, float(SD.X / 4), 0.0f , BackbuttonAndTextureSize.X, BackbuttonAndTextureSize.Y, 0.0f, 0.0f, 1.0f, 0.25f);


		AddHitBox(FVector2D(float(SD.X / 4), 0.0f), BackbuttonAndTextureSize, "Back", false);

		AddHitBox(FVector2D(float(SD.X / 4), float(SD.X / 8)), BoxTexSize, "Classic", false);

		if (GI->GetUnlockedArray()[100]) //if unlocked (false means its unlocked)
		{
			DrawTexture(LockTexture, float((SD.X / 2) + (SD.X / 8)) - BoxTexSize.Y / 2, float(SD.X / 7.3f), BoxTexSize.Y, BoxTexSize.Y, 0.0f, 0.0f, 1.0f, 1.0f);
		}
		else //draw lock texture
		{
			AddHitBox(FVector2D(float(SD.X / 2), float(SD.X / 8)), BoxTexSize, "Teleporters", false);
		}
		if (GI->GetUnlockedArray()[200])  //if unlocked
		{
			DrawTexture(LockTexture, float((SD.X / 4) + (SD.X / 8)) - BoxTexSize.Y / 2, float(SD.X / 8 + SD.X / 8 * 1.49f), BoxTexSize.Y, BoxTexSize.Y, 0.0f, 0.0f, 1.0f, 1.0f);
			//AddHitBox(FVector2D(float(SD.X / 4), float(SD.X / 8)), BoxTexSize, "WizardLevels", false);
		}
		else //draw lock texture
		{
			AddHitBox(FVector2D(float(SD.X / 4), float(SD.X / 8 + SD.X / 8 * 1.5f)), BoxTexSize, "Wizards", false);
		}
		if (GI->GetUnlockedArray()[300])  //if unlocked
		{
			DrawTexture(LockTexture, float((SD.X / 2) + (SD.X / 8)) - BoxTexSize.Y / 2, float(SD.X / 8 + SD.X / 8 * 1.49f), BoxTexSize.Y, BoxTexSize.Y, 0.0f, 0.0f, 1.0f, 1.0f);
		}
		else
		{
			AddHitBox(FVector2D(float(SD.X / 2), float(SD.X / 8 + SD.X / 8 * 1.5f)), BoxTexSize, "TeleportWizards", false);
		}
	}
#pragma endregion DrawLevelTypes
#pragma region DrawLevelSelect 
	else if (CurrentScreen == EJumpyFrogsDrawScreen::LevelSelect)
	{
		#pragma region DrawOneToTwelve
		if (LevelSelect == ELevelSelectScreen::OneToTwelve)
		{
			BoxTexSize = FVector2D(SD.X / 8, SD.X / 8);
			FVector2D BackbuttonAndTextureSize = FVector2D(SD.X / 2, SD.X / 8);

			//AddHitBox(FVector2D(0.0f, 0.0f), SD, "EmptyHitBox", false); //empty hit box so we dont click anything in the level

			//DrawTexture(GreenLayer, SD.X/4, 0.0f, SD.X/2, SD.X/2, 0.0f, 0.0f, 1.0f, 1.0f);
			DrawTexture(PlayLevelMenu_1, SD.X / 4, 0.0f, SD.X / 2, SD.X / 2, 0.0f, 0.0f, 1.0f, 1.0f);

			//DrawTexture(GoBackArrow, float(SD.X / 4), 0.0f, BackbuttonAndTextureSize.X, BackbuttonAndTextureSize.Y, 0.0f, 0.0f, 1.0f, 0.25f);
			AddHitBox(FVector2D(float(SD.X / 4), 0.0f), BackbuttonAndTextureSize, "Back", false);

			DrawTexture(Arrows, SD.X / 8 * 6.5f, SD.X / 8 * 2.7f, SD.X / 8, SD.X / 8 / 2, 0.0f, 0.0f, 1.0f, 0.5f);
			AddHitBox(FVector2D(SD.X / 8 * 6.5f, SD.X / 8 * 2.7f), FVector2D(SD.X / 8, SD.X / 8 / 2), "NextPage", false);

			float PosX = SD.X / 4;
			float PosY = SD.X / 8;

			for (int32 i = 1; i < 13; ++i)
			{
				if (GI->GetUnlockedArray()[i + DeltaLevel - 1])
				{
					DrawTexture(LockTexture, PosX, PosY, BoxTexSize.X, BoxTexSize.Y, 0.0f, 0.0f, 1.0f, 1.0f);
				}
				else
				{
					if (GI->GetHighScoreArray()[i + DeltaLevel - 1] >= HS3StarsLimitArray[i + DeltaLevel])
					{
						DrawTexture(Stars, PosX + BoxTexSize.X * 0.125, PosY + BoxTexSize.X * 0.65f, BoxTexSize.X * 0.75f, BoxTexSize.Y * 0.25f, 0.0f, 0.0f, 1.0f, 0.333333f);
					}
					else if (GI->GetHighScoreArray()[i + DeltaLevel - 1] >= HS2StarsLimitArray[i + DeltaLevel])
					{
						DrawTexture(Stars, PosX + BoxTexSize.X * 0.125, PosY + BoxTexSize.X * 0.65f, BoxTexSize.X * 0.75f, BoxTexSize.Y * 0.25f, 0.0f, 0.333333f, 1.0f, 0.333333f);
					}
					else if (GI->GetHighScoreArray()[i + DeltaLevel - 1] > 100)
					{
						DrawTexture(Stars, PosX + BoxTexSize.X * 0.125, PosY + BoxTexSize.X * 0.65f, BoxTexSize.X * 0.75f, BoxTexSize.Y * 0.25f, 0.0f, 0.666666f, 1.0f, 0.333333f);
					}

					AddHitBox(FVector2D(PosX, PosY), BoxTexSize, FName(*FString::FromInt(i)), false);
				}
				PosX += BoxTexSize.X;
				if (PosX > (SD.X / 4 + BoxTexSize.X * 3))
				{
					PosY += BoxTexSize.X;
					PosX = SD.X / 4;
				}
			}
			//AddHitBox(FVector2D(SD.X - BoxTexSize.X, (SD.Y - BoxTexSize.X)), BoxTexSize, "SocialMedia", false);
		}
		#pragma endregion DrawOneToTwelve
		#pragma region DrawThirteenToTwentyFour
		else if (LevelSelect == ELevelSelectScreen::ThirteenToTwentyFour)
		{
			BoxTexSize = FVector2D(SD.X / 8, SD.X / 8);
			FVector2D BackbuttonAndTextureSize = FVector2D(SD.X / 2, SD.X / 8);

			//AddHitBox(FVector2D(0.0f, 0.0f), SD, "EmptyHitBox", false); //empty hit box so we dont click anything in the level

			//DrawTexture(GreenLayer, SD.X / 4, 0.0f, SD.X / 2, SD.X / 2, 0.0f, 0.0f, 1.0f, 1.0f);
			DrawTexture(PlayLevelMenu_2, SD.X / 4, 0.0f, SD.X / 2, SD.X / 2, 0.0f, 0.0f, 1.0f, 1.0f);

			//DrawTexture(GoBackArrow, float(SD.X / 4), 0.0f, BackbuttonAndTextureSize.X, BackbuttonAndTextureSize.Y, 0.0f, 0.0f, 1.0f, 0.25f);
			AddHitBox(FVector2D(float(SD.X / 4), 0.0f), BackbuttonAndTextureSize, "Back", false);

			if (LevelType == ELevelType::TeleportWizards)
			{
				DrawTexture(GreenLayer, SD.X / 4, SD.X / 4 + BoxTexSize.X, SD.X / 2, BoxTexSize.X, 0.0f, 0.75f, 1.0f, 0.25f);
			}
			else
			{
				DrawTexture(Arrows, SD.X / 8 * 6.5f, SD.X / 8 * 2.7f, SD.X / 8, SD.X / 8 / 2, 0.0f, 0.0f, 1.0f, 0.5f);
				AddHitBox(FVector2D(SD.X / 8 * 6.5f, SD.X / 8 * 2.7f), FVector2D(SD.X / 8, SD.X / 8 / 2), "NextPage", false);
			}


			DrawTexture(Arrows, SD.X / 8 * 0.5f, SD.X / 8 * 2.7f, SD.X / 8, SD.X / 8 / 2, 0.0f, 0.5f, 1.0f, 0.5f);
			AddHitBox(FVector2D(SD.X / 8 * 0.5f, SD.X / 8 * 2.7f), FVector2D(SD.X / 8, SD.X / 8 / 2), "PrevPage", false);


			float PosX = SD.X / 4;
			float PosY = SD.X / 8;
			int32 MaxLevel = 25;
			if (DeltaLevel == 300) { MaxLevel = 21; }

			for (int32 i = 13; i < MaxLevel; ++i)
			{
				if (GI->GetUnlockedArray()[i + DeltaLevel - 1])
				{
					DrawTexture(LockTexture, PosX, PosY, BoxTexSize.X, BoxTexSize.Y, 0.0f, 0.0f, 1.0f, 1.0f);
				}
				else
				{
					if (GI->GetHighScoreArray()[i + DeltaLevel - 1] >= HS3StarsLimitArray[i + DeltaLevel])
					{//ThreeStars
						DrawTexture(Stars, PosX + BoxTexSize.X * 0.125, PosY + BoxTexSize.X * 0.65f, BoxTexSize.X * 0.75f, BoxTexSize.Y * 0.25f, 0.0f, 0.0f, 1.0f, 0.333333f);
					}
					else if (GI->GetHighScoreArray()[i + DeltaLevel - 1] >= HS2StarsLimitArray[i + DeltaLevel])
					{//TwoStars
						DrawTexture(Stars, PosX + BoxTexSize.X * 0.125, PosY + BoxTexSize.X * 0.65f, BoxTexSize.X * 0.75f, BoxTexSize.Y * 0.25f, 0.0f, 0.333333f, 1.0f, 0.333333f);
					}
					else if (GI->GetHighScoreArray()[i + DeltaLevel - 1] > 100)
					{//OneStar
						DrawTexture(Stars, PosX + BoxTexSize.X * 0.125, PosY + BoxTexSize.X * 0.65f, BoxTexSize.X * 0.75f, BoxTexSize.Y * 0.25f, 0.0f, 0.666666f, 1.0f, 0.333333f);
					}
					AddHitBox(FVector2D(PosX, PosY), BoxTexSize, FName(*FString::FromInt(i)), false);
				}
				PosX += BoxTexSize.X;
				if (PosX > (SD.X / 4 + BoxTexSize.X * 3))
				{
					PosY += BoxTexSize.X;
					PosX = SD.X / 4;
				}
			}
		}
		#pragma endregion DrawThirteenToTwentyFour
		#pragma region DrawTwentyFiveToThirtySix
		else if (LevelSelect == ELevelSelectScreen::TwentyFiveToThirtySix)
		{
			BoxTexSize = FVector2D(SD.X / 8, SD.X / 8);
			FVector2D BackbuttonAndTextureSize = FVector2D(SD.X / 2, SD.X / 8);

			//AddHitBox(FVector2D(0.0f, 0.0f), SD, "EmptyHitBox", false); //empty hit box so we dont click anything in the level

			//DrawTexture(GreenLayer, SD.X / 4, 0.0f, SD.X / 2, SD.X / 2, 0.0f, 0.0f, 1.0f, 1.0f);
			DrawTexture(PlayLevelMenu_3, SD.X / 4, 0.0f, SD.X / 2, SD.X / 2, 0.0f, 0.0f, 1.0f, 1.0f);

			//DrawTexture(GoBackArrow, float(SD.X / 4), 0.0f, BackbuttonAndTextureSize.X, BackbuttonAndTextureSize.Y, 0.0f, 0.0f, 1.0f, 0.25f);
			AddHitBox(FVector2D(float(SD.X / 4), 0.0f), BackbuttonAndTextureSize, "Back", false);


			if (LevelType == ELevelType::Classic)
			{
				DrawTexture(GreenLayer, SD.X / 4, SD.X / 4 + BoxTexSize.X, SD.X / 2, BoxTexSize.X, 0.0f, 0.75f, 1.0f, 0.25f);
			}
			else if (LevelType == ELevelType::Teleporters)
			{
				DrawTexture(Arrows, SD.X / 8 * 6.5f, SD.X / 8 * 2.7f, SD.X / 8, SD.X / 8 / 2, 0.0f, 0.0f, 1.0f, 0.5f);
				AddHitBox(FVector2D(SD.X / 8 * 6.5f, SD.X / 8 * 2.7f), FVector2D(SD.X / 8, SD.X / 8 / 2), "NextPage", false);
				/*DrawTexture(Arrows, SD.X / 8 * 6.5f, SD.X / 8 * 2.7f, SD.X / 8, SD.X / 8 / 2, 0.0f, 0.0f, 1.0f, 0.5f);
				AddHitBox(FVector2D(SD.X / 8 * 6.5f, SD.X / 8 * 2.7f), FVector2D(SD.X / 8, SD.X / 8 / 2), "NextPage", false);*/
			}
			else if (LevelType == ELevelType::Wizards || LevelType == ELevelType::TeleportWizards)
			{
				DrawTexture(GreenLayer, SD.X / 4, SD.X / 4, SD.X / 2, BoxTexSize.X * 2, 0.0f, 0.5f, 1.0f, 0.5f);
			}
			/*else if (LevelType == ELevelType::TeleportWizards)
			{

			}*/
			/*if (DeltaLevel == 0)
			{
				DrawTexture(GreenLayer, SD.X / 4, SD.X / 4 + BoxTexSize.X, SD.X / 2, BoxTexSize.X, 0.0f, 0.75f, 1.0f, 0.25f);
			}
			else if (DeltaLevel == 200)
			{
				DrawTexture(GreenLayer, SD.X / 4, SD.X / 4, SD.X / 2, BoxTexSize.X * 2, 0.0f, 0.5f, 1.0f, 0.5f);
			}
			else
			{
				DrawTexture(Arrows, SD.X / 8 * 6.5f, SD.X / 8 * 2.7f, SD.X / 8, SD.X / 8 / 2, 0.0f, 0.0f, 1.0f, 0.5f);
				AddHitBox(FVector2D(SD.X / 8 * 6.5f, SD.X / 8 * 2.7f), FVector2D(SD.X / 8, SD.X / 8 / 2), "NextPage", false);
			}*/
			DrawTexture(Arrows, SD.X / 8 * 0.5f, SD.X / 8 * 2.7f, SD.X / 8, SD.X / 8 / 2, 0.0f, 0.5f, 1.0f, 0.5f);
			AddHitBox(FVector2D(SD.X / 8 * 0.5f, SD.X / 8 * 2.7f), FVector2D(SD.X / 8, SD.X / 8 / 2), "PrevPage", false);


			float PosX = SD.X / 4;
			float PosY = SD.X / 8;
			int32 MaxLev = 37;
			if (DeltaLevel == 0) { MaxLev = 33; }
			else if (DeltaLevel == 200) { MaxLev = 29; }
			for (int32 i = 25; i < MaxLev; ++i)
			{
				if (GI->GetUnlockedArray()[i + DeltaLevel])
				{
					DrawTexture(LockTexture, PosX, PosY, BoxTexSize.X, BoxTexSize.Y, 0.0f, 0.0f, 1.0f, 1.0f);
				}
				else
				{
					if (GI->GetHighScoreArray()[i + DeltaLevel - 1] >= HS3StarsLimitArray[i + DeltaLevel])
					{//ThreeStars
						DrawTexture(Stars, PosX + BoxTexSize.X * 0.125, PosY + BoxTexSize.X * 0.65f, BoxTexSize.X * 0.75f, BoxTexSize.Y * 0.25f, 0.0f, 0.0f, 1.0f, 0.333333f);
					}//TwoStars
					else if (GI->GetHighScoreArray()[i + DeltaLevel - 1] >= HS2StarsLimitArray[i + DeltaLevel])
					{
						DrawTexture(Stars, PosX + BoxTexSize.X * 0.125, PosY + BoxTexSize.X * 0.65f, BoxTexSize.X * 0.75f, BoxTexSize.Y * 0.25f, 0.0f, 0.333333f, 1.0f, 0.333333f);
					}
					else if (GI->GetHighScoreArray()[i + DeltaLevel - 1] > 100)
					{//OneStar
						DrawTexture(Stars, PosX + BoxTexSize.X * 0.125, PosY + BoxTexSize.X * 0.65f, BoxTexSize.X * 0.75f, BoxTexSize.Y * 0.25f, 0.0f, 0.666666f, 1.0f, 0.333333f);
					}
					AddHitBox(FVector2D(PosX, PosY), BoxTexSize, FName(*FString::FromInt(i)), false);
				}
				PosX += BoxTexSize.X;
				if (PosX > (SD.X / 4 + BoxTexSize.X * 3))
				{
					PosY += BoxTexSize.X;
					PosX = SD.X / 4;
				}
			}
		}
		#pragma endregion DrawTwentyFiveToThirtySix
		#pragma region DrawThirtySevenToFourthyEight
		else if (LevelSelect == ELevelSelectScreen::ThirtySevenToFourthyEight)
		{
			BoxTexSize = FVector2D(SD.X / 8, SD.X / 8);
			FVector2D BackbuttonAndTextureSize = FVector2D(SD.X / 2, SD.X / 8);

			//AddHitBox(FVector2D(0.0f, 0.0f), SD, "EmptyHitBox", false); //empty hit box so we dont click anything in the level

			//DrawTexture(GreenLayer, SD.X / 4, 0.0f, SD.X / 2, SD.X / 2, 0.0f, 0.0f, 1.0f, 1.0f);
			DrawTexture(PlayLevelMenu_4, SD.X / 4, 0.0f, SD.X / 2, SD.X / 2, 0.0f, 0.0f, 1.0f, 1.0f);

			//DrawTexture(GoBackArrow, float(SD.X / 4), 0.0f, BackbuttonAndTextureSize.X, BackbuttonAndTextureSize.Y, 0.0f, 0.0f, 1.0f, 0.25f);
			AddHitBox(FVector2D(float(SD.X / 4), 0.0f), BackbuttonAndTextureSize, "Back", false);

			/*DrawTexture(Arrows, SD.X / 8 * 6.5f, SD.X / 8 * 2.7f, SD.X / 8, SD.X / 8 / 2, 0.0f, 0.0f, 1.0f, 0.5f);
			AddHitBox(FVector2D(SD.X / 8 * 6.5f, SD.X / 8 * 2.7f), FVector2D(SD.X / 8, SD.X / 8 / 2), "NextPage", false);*/

			DrawTexture(Arrows, SD.X / 8 * 0.5f, SD.X / 8 * 2.7f, SD.X / 8, SD.X / 8 / 2, 0.0f, 0.5f, 1.0f, 0.5f);
			AddHitBox(FVector2D(SD.X / 8 * 0.5f, SD.X / 8 * 2.7f), FVector2D(SD.X / 8, SD.X / 8 / 2), "PrevPage", false);


			float PosX = SD.X / 4;
			float PosY = SD.X / 8;

			for (int32 i = 37; i < 41; ++i)
			{
				if (GI->GetUnlockedArray()[i + DeltaLevel])
				{
					DrawTexture(LockTexture, PosX, PosY, BoxTexSize.X, BoxTexSize.Y, 0.0f, 0.0f, 1.0f, 1.0f);
				}
				else
				{
					if (GI->GetHighScoreArray()[i + DeltaLevel - 1] >= HS3StarsLimitArray[i + DeltaLevel])
					{//ThreeStars
						DrawTexture(Stars, PosX + BoxTexSize.X * 0.125, PosY + BoxTexSize.X * 0.65f, BoxTexSize.X * 0.75f, BoxTexSize.Y * 0.25f, 0.0f, 0.0f, 1.0f, 0.333333f);
					}
					else if (GI->GetHighScoreArray()[i + DeltaLevel - 1] >= HS2StarsLimitArray[i + DeltaLevel])
					{//TwoStars
						DrawTexture(Stars, PosX + BoxTexSize.X * 0.125, PosY + BoxTexSize.X * 0.65f, BoxTexSize.X * 0.75f, BoxTexSize.Y * 0.25f, 0.0f, 0.333333f, 1.0f, 0.333333f);
					}
					else if (GI->GetHighScoreArray()[i + DeltaLevel - 1] > 100)
					{//OneStar
						DrawTexture(Stars, PosX + BoxTexSize.X * 0.125, PosY + BoxTexSize.X * 0.65f, BoxTexSize.X * 0.75f, BoxTexSize.Y * 0.25f, 0.0f, 0.666666f, 1.0f, 0.333333f);
					}
					AddHitBox(FVector2D(PosX, PosY), BoxTexSize, FName(*FString::FromInt(i)), false);
				}
				PosX += BoxTexSize.X;
				if (PosX > (SD.X / 4 + BoxTexSize.X * 3))
				{
					PosY += BoxTexSize.X;
					PosX = SD.X / 4;
				}
			}
		}
		#pragma endregion DrawThirtySevenToFourthyEight 
	}
#pragma endregion DrawLevelSelect 

#pragma region DrawCredits
	else if (CurrentScreen == EJumpyFrogsDrawScreen::Credits)
	{
		DrawTexture(CreditsText, SD.X / 4, 0.0f, SD.X / 2, SD.X / 2, 0.0f, 0.0f, 1.0f, 1.0f);
		AddHitBox(FVector2D(0.0f, 0.0f), SD, "CreditsHitBox", false); //empty hit box so we dont click anything in the level
	}
#pragma endregion DrawCredits
#pragma region DrawConfirmation
	else if (CurrentScreen == EJumpyFrogsDrawScreen::ResetConfirmation)
	{
		//AddHitBox(FVector2D(0.0f, 0.0f), SD, "EmptyHitBox", false); //empty hit box so we dont click anything in the level
		//draw green background , copied from pause menu
		//FVector2D IconHitBox = FVector2D(IconSize, IconSize);
		FVector2D BackgroundPos = FVector2D(float(SD.X / 2) - (SD.X / 16 * 3.5), float((SD.X / 2 / 2.7f) - (SD.X / 16 * 10 / 5)));
		//DrawTexture(GreenLayer, SD.X/4, SD.Y/2 - SD.X / 16, SD.X / 2, SD.X / 8, 0.0f, 0.0f, 1.0f, 0.23f);
		DrawTexture(GreenLayer, SD.X * 0.05f, SD.X * 0.1f, SD.X * 0.9f, SD.Y - SD.X * 0.2f, 0.0f, 0.25f, 1.0f, 0.75f);
		//		DrawText("Reset Game Data ??", FColor::Yellow, 50, 50, HUDFont);
		float tempfontsiz = 1.0;
		FVector2D QuestionTextSize;
		FString beseda = ScreenTexts[10];// TEXT("Reset Game Data ??")
		for (int32 i = 0; i < 100; i++)
		{
			GetTextSize(beseda, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
			if (QuestionTextSize.X > SD.X / 2 * 0.98f)
			{
				tempfontsiz -= 0.01f;
			}
			else
			{
				break;
			}
		}
		for (int32 i = 0; i < 100; i++)
		{
			GetTextSize(beseda, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
			if (QuestionTextSize.X < SD.X / 2 * 0.85f)
			{
				tempfontsiz += 0.01f;
			}
			else
			{
				break;
			}
		}
		//DrawText(beseda,MyColor, (SD.X - QuestionTextSize.X) / 2.0f,	(SD.Y - QuestionTextSize.Y) / 2.0f, HUDFont, tempfontsiz);
		DrawText(beseda, MyColor, (SD.X - QuestionTextSize.X) / 2.0f, SD.X * 0.125f + QuestionTextSize.Y * 0.75f, HUDFont, tempfontsiz);
		//buttons yes and no , copied from library
		//DrawTexture(Buttons2, SD.X / 8, SD.Y / 8 * 5.9f, SD.X / 4, SD.Y / 5, 0.25f, 0.0f, 0.25f, 0.25f);
		/*
		DrawTexture(Buttons2, SD.X / 4, SD.Y / 2 + SD.X / 12 , SD.X / 8, SD.X / 8, 0.25f, 0.0f, 0.25f, 0.25f);
		AddHitBox(FVector2D(SD.X / 4, SD.Y / 2 + SD.X / 12), FVector2D(SD.X / 8, SD.X / 8), "No", false);
		//draw library NextTip button
		DrawTexture(Buttons2, SD.X - SD.X/4 - SD.X/8, SD.Y / 2 + SD.X / 12, SD.X / 8, SD.X / 8, 0.5f, 0.0f, 0.25f, 0.25f);
		AddHitBox(FVector2D(SD.X - SD.X / 4 - SD.X / 8, SD.Y / 2 + SD.X / 12), FVector2D(SD.X / 8, SD.X / 8), "Yes", false);
		*/

		FVector2D IconSizeR(FVector2D(SD.X / 16 * 10 / 6, SD.X / 16 * 10 / 6));
		float IconYPos = SD.X * 0.1f + (SD.Y - SD.X * 0.2f) * 0.75f - IconSizeR.X / 2;
		DrawTexture(Buttons2, SD.X * 0.25f - IconSizeR.X / 2.0f, IconYPos, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.25f, 0.0f, 0.25f, 0.25f);
		AddHitBox(FVector2D(SD.X * 0.25f - IconSizeR.X / 2.0f, IconYPos), IconSizeR, "No", false);

		DrawTexture(Buttons2, SD.X * 0.75f - IconSizeR.X / 2.0f, IconYPos, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.5f, 0.0f, 0.25f, 0.25f);
		AddHitBox(FVector2D(SD.X * 0.75f - IconSizeR.X / 2.0f, IconYPos), IconSizeR, "Yes", false);

		}
#pragma endregion DrawConfirmation
#pragma region DrawSecondConfirmation
	else if (CurrentScreen == EJumpyFrogsDrawScreen::Reset2ndConfirmation)
	{
		//AddHitBox(FVector2D(0.0f, 0.0f), SD, "EmptyHitBox", false);
		//DrawTexture(GreenLayer, SD.X / 4, SD.Y / 2 - SD.X / 16, SD.X / 2, SD.X / 8, 0.0f, 0.0f, 1.0f, 1.0f);
		//DrawTexture(GreenLayer, SD.X / 4, SD.Y / 2 - SD.X / 16, SD.X / 2, SD.X / 8, 0.0f, 0.0f, 1.0f, 0.23f);
		DrawTexture(GreenLayer, SD.X * 0.05f, SD.X * 0.1f, SD.X * 0.9f, SD.Y - SD.X * 0.2f, 0.0f, 0.25f, 1.0f, 0.75f);
		float tempfontsiz = 1.0;
		FVector2D QuestionTextSize;
		FString beseda = ScreenTexts[11];// TEXT("Reset Game Data ??")
		for (int32 i = 0; i < 100; i++)
		{
			GetTextSize(beseda, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
			if (QuestionTextSize.X > SD.X / 2 * 0.98f)
			{
				tempfontsiz -= 0.01f;
			}
			else
			{
				break;
			}
		}
		for (int32 i = 0; i < 100; i++)
		{
			GetTextSize(beseda, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
			if (QuestionTextSize.X < SD.X / 2 * 0.85f)
			{
				tempfontsiz += 0.01f;
			}
			else
			{
				break;
			}
		}
		DrawText(beseda, MyColor, (SD.X - QuestionTextSize.X) / 2.0f, SD.X * 0.125f + QuestionTextSize.Y * 0.75f, HUDFont, tempfontsiz);
		//DrawText(beseda, MyColor, (SD.X - QuestionTextSize.X) / 2.0f, (SD.Y - QuestionTextSize.Y) / 2.0f, HUDFont, tempfontsiz);
		//buttons yes and no
		/*
		DrawTexture(Buttons2, SD.X / 4, SD.Y / 2 + SD.X / 12, SD.X / 8, SD.X / 8, 0.25f, 0.0f, 0.25f, 0.25f);
		AddHitBox(FVector2D(SD.X / 4, SD.Y / 2 + SD.X / 12), FVector2D(SD.X / 8, SD.X / 8), "No", false);

		DrawTexture(Buttons2, SD.X - SD.X / 4 - SD.X / 8, SD.Y / 2 + SD.X / 12, SD.X / 8, SD.X / 8, 0.5f, 0.0f, 0.25f, 0.25f);
		AddHitBox(FVector2D(SD.X - SD.X / 4 - SD.X / 8, SD.Y / 2 + SD.X / 12), FVector2D(SD.X / 8, SD.X / 8), "Yes", false);
		*/
		FVector2D IconSizeR(FVector2D(SD.X / 16 * 10 / 6, SD.X / 16 * 10 / 6));
		float IconYPos = SD.X * 0.1f + (SD.Y - SD.X * 0.2f) * 0.75f - IconSizeR.X / 2;
		DrawTexture(Buttons2, SD.X * 0.25f - IconSizeR.X / 2.0f, IconYPos, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.25f, 0.0f, 0.25f, 0.25f);
		AddHitBox(FVector2D(SD.X * 0.25f - IconSizeR.X / 2.0f, IconYPos), IconSizeR, "No", false);

		DrawTexture(Buttons2, SD.X * 0.75f - IconSizeR.X / 2.0f, IconYPos, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.5f, 0.0f, 0.25f, 0.25f);
		AddHitBox(FVector2D(SD.X * 0.75f - IconSizeR.X / 2.0f, IconYPos), IconSizeR, "Yes", false);

		}
#pragma endregion DrawSecondConfirmation

#pragma region DrawLanguageSelect 
	else if (CurrentScreen == EJumpyFrogsDrawScreen::Language)
	{
		float PosX = SD.X / 4.0f;
		float PosY = (SD.Y - (SD.X / 2.0f)) / 2.0f;
		DrawTexture(Flags, PosX, PosY, SD.X / 2.0f, SD.X / 8.0f, 0.0f, 0.0f, 1.0f, 1.0f);
		FVector2D FlagSize = FVector2D(SD.X / 8.0f, SD.X / 6.0f / 2.0f);
		for (int32 i = 0; i < 4; i++) //Change to 3 to remove chinese option for (int32 i = 0; i < 24; i++) 
		{
			AddHitBox(FVector2D(PosX, PosY), FlagSize, FName(*FString::FromInt(i)), false);
			if (i == 3 || i == 7 || i == 11 || i == 15 || i == 19) { PosY += FlagSize.Y; PosX = SD.X / 4.0f; }
			else { PosX += FlagSize.X; }
		}
	}
	else if (CurrentScreen == EJumpyFrogsDrawScreen::ChineseType)
	{
		DrawTexture(ChinaLangSel, SD.X / 2 - (SD.Y / 4 * 1.5f), SD.Y / 4, SD.Y / 4, SD.Y / 2, 0.0f, 0.0f, 0.5f, 1.0f);
		AddHitBox(FVector2D(SD.X / 2 - (SD.Y / 4 * 1.5f), SD.Y / 4), FVector2D(SD.Y / 4, SD.Y / 2), "Tradi", false);
		DrawTexture(ChinaLangSel, SD.X / 2 + (SD.Y / 4 * 0.5f), SD.Y / 4, SD.Y / 4, SD.Y / 2, 0.5f, 0.0f, 0.5f, 1.0f);
		AddHitBox(FVector2D(SD.X / 2 + (SD.Y / 4 * 0.5f), SD.Y / 4), FVector2D(SD.Y / 4, SD.Y / 2), "Simpl", false);
		}
#pragma endregion DrawLanguageSelec
#pragma region TODOImplementStuff
	//else if (bDrawRestPurchase) //restore purchase menu
	//{

	//	AddHitBox(FVector2D(0.0f, 0.0f), SD, "EmptyHitBox", false); //empty hit box so we dont click anything in the level
	//	//DrawTexture(GreenLayer, SD.X / 16 * 8 - SD.X / 16 * 10 / 2, SD.X / 16 * 8 / 2.9f , SD.X / 16 * 10, SD.X / 16 * 4, 0.0f, 0.25f, 1.0f, 0.75f);
	//	DrawTexture(GreenLayer, SD.X * 0.05f, SD.X * 0.1f, SD.X * 0.9f, SD.Y - SD.X * 0.2f, 0.0f, 0.25f, 1.0f, 0.75f);

	//	FVector2D IconSizeR(FVector2D(SD.X / 16 * 10 / 6, SD.X / 16 * 10 / 6));
	//	//float IconYPos = SD.X / 16 * 8 / 2; //SD.X * 3 / 8

	//	float IconYPos = SD.X * 0.1f + (SD.Y - SD.X * 0.2f) * 0.75f - IconSizeR.X / 2;

	//	DrawTexture(HUDbuttons1b, SD.X * 0.25f - IconSizeR.X / 2.0f, IconYPos, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.75f, 0.5f, 0.25f, 0.25f);
	//	AddHitBox(FVector2D(SD.X * 0.25f - IconSizeR.X / 2.0f, IconYPos), IconSizeR, "Cancel", false);

	//	/*DrawTexture(HUDbuttonsBuy, SD.X * 0.5f - IconSizeR.X / 2.0f, IconYPos, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.5f, 0.0f, 0.5f, 1.0f);
	//	AddHitBox(FVector2D(SD.X * 0.5f - IconSizeR.X / 2.0f, IconYPos), IconSizeR, "RestorePurch", false);*/

	//	DrawTexture(HUDbuttonsBuy, SD.X * 0.75f - IconSizeR.X / 2.0f, IconYPos, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.5f, 0.0f, 0.5f, 0.5f);
	//	AddHitBox(FVector2D(SD.X * 0.75f - IconSizeR.X / 2.0f, IconYPos), IconSizeR, "ConfRestPurch", false);

	//	float tempfontsiz = 1.0;
	//	FVector2D QuestionTextSize;
	//	FString beseda = ScreenTexts[18]; // TEXT("Restore Purchase!")
	//	FString beseda2 = ScreenTexts[19];
	//	FString beseda3 = ScreenTexts[20];

	//	FString LongerWord;

	//	if (beseda2.Len() > beseda3.Len())
	//	{
	//		LongerWord = beseda2;
	//	}
	//	else
	//	{
	//		LongerWord = beseda3;
	//	}
	//	if (SelLang == 3 || SelLang == 4) //added so that chinese letters are not too big
	//	{
	//		for (int32 i = 0; i < 100; i++)
	//		{
	//			GetTextSize(LongerWord, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//			if (QuestionTextSize.Y * 3.0f > SD.Y * 0.25f)
	//			{
	//				tempfontsiz -= 0.02f;
	//			}
	//			else
	//			{
	//				break;
	//			}
	//		}
	//	}
	//	else
	//	{
	//		for (int32 i = 0; i < 100; i++)
	//		{
	//			GetTextSize(LongerWord, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//			if (QuestionTextSize.X > SD.X * 0.85f)
	//			{
	//				tempfontsiz -= 0.01f;
	//			}
	//			else
	//			{
	//				break;
	//			}
	//		}
	//		for (int32 i = 0; i < 100; i++)
	//		{
	//			GetTextSize(LongerWord, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//			if (QuestionTextSize.X < SD.X * 0.7f)
	//			{
	//				tempfontsiz += 0.01f;
	//			}
	//			else
	//			{
	//				break;
	//			}
	//		}
	//	}

	//	//DrawText(beseda, MyColor, (SD.X - QuestionTextSize.X) / 2.0f, (SD.Y - QuestionTextSize.Y) / 2.0f, HUDFont, tempfontsiz);
	//	GetTextSize(beseda2, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//	DrawText(beseda2, MyColor, (SD.X - QuestionTextSize.X) / 2.0f, SD.X * 0.125f + QuestionTextSize.Y * 1.5f, HUDFont, tempfontsiz);
	//	GetTextSize(beseda3, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//	//DrawText(beseda2, MyColor, (SD.X - QuestionTextSize.X) / 2.0f, (SD.Y - QuestionTextSize.Y) / 2.0f + QuestionTextSize.Y * 2 , HUDFont, tempfontsiz);
	//	DrawText(beseda3, MyColor, (SD.X - QuestionTextSize.X) / 2.0f, SD.X * 0.125f + QuestionTextSize.Y * 3.0f, HUDFont, tempfontsiz);
	//	GetTextSize(beseda, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//	DrawText(beseda, MyColor, (SD.X - QuestionTextSize.X) / 2.0f, SD.X * 0.125f, HUDFont, tempfontsiz);
	//	}
	//else if (bDrawThankYou) //restore purchase menu
	//{
	//	AddHitBox(FVector2D(0.0f, 0.0f), SD, "EmptyHitBox", false); //empty hit box so we dont click anything in the level
	//	DrawTexture(GreenLayer, SD.X * 0.05f, SD.X * 0.1f, SD.X * 0.9f, SD.Y - SD.X * 0.2f, 0.0f, 0.25f, 1.0f, 0.75f);
	//	FVector2D IconSizeR(FVector2D(SD.X / 16 * 10 / 6, SD.X / 16 * 10 / 6));
	//	float IconYPos = SD.X * 0.1f + (SD.Y - SD.X * 0.2f) * 0.75f - IconSizeR.X / 2;

	//	DrawTexture(HUDbuttons1b, SD.X * 0.5f - IconSizeR.X / 2.0f, IconYPos, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.75f, 0.0f, 0.25f, 0.25f);
	//	AddHitBox(FVector2D(SD.X * 0.5f - IconSizeR.X / 2.0f, IconYPos), IconSizeR, "Thanks", false);
	//	float tempfontsiz = 1.0;
	//	FVector2D QuestionTextSize;
	//	FString beseda = ScreenTexts[22]; // TEXT("Purchase completed, thank you.")

	//	for (int32 i = 0; i < 100; i++)
	//	{
	//		GetTextSize(beseda, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//		if (QuestionTextSize.X > SD.X * 0.85f)
	//		{
	//			tempfontsiz -= 0.01f;
	//		}
	//		else
	//		{
	//			break;
	//		}
	//	}
	//	for (int32 i = 0; i < 100; i++)
	//	{
	//		GetTextSize(beseda, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//		if (QuestionTextSize.X < SD.X * 0.7f)
	//		{
	//			tempfontsiz += 0.01f;
	//		}
	//		else
	//		{
	//			break;
	//		}
	//	}
	//	//GetTextSize(beseda2, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//	DrawText(beseda, MyColor, (SD.X - QuestionTextSize.X) / 2.0f, SD.X * 0.125f + QuestionTextSize.Y * 1.0f, HUDFont, tempfontsiz);
	//	}
	//else if (bDrawRestoreSuccessful) //restore purchase menu
	//{
	//	AddHitBox(FVector2D(0.0f, 0.0f), SD, "EmptyHitBox", false); //empty hit box so we dont click anything in the level
	//	DrawTexture(GreenLayer, SD.X * 0.05f, SD.X * 0.1f, SD.X * 0.9f, SD.Y - SD.X * 0.2f, 0.0f, 0.25f, 1.0f, 0.75f);
	//	FVector2D IconSizeR(FVector2D(SD.X / 16 * 10 / 6, SD.X / 16 * 10 / 6));
	//	float IconYPos = SD.X * 0.1f + (SD.Y - SD.X * 0.2f) * 0.75f - IconSizeR.X / 2;

	//	DrawTexture(HUDbuttons1b, SD.X * 0.5f - IconSizeR.X / 2.0f, IconYPos, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.75f, 0.0f, 0.25f, 0.25f);
	//	AddHitBox(FVector2D(SD.X * 0.5f - IconSizeR.X / 2.0f, IconYPos), IconSizeR, "Thanks", false);
	//	float tempfontsiz = 1.0;
	//	FVector2D QuestionTextSize;
	//	FString beseda = ScreenTexts[26]; // TEXT("Purchase completed, thank you.")
	//	for (int32 i = 0; i < 100; i++)
	//	{
	//		GetTextSize(beseda, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//		if (QuestionTextSize.X > SD.X * 0.85f)
	//		{
	//			tempfontsiz -= 0.01f;
	//		}
	//		else
	//		{
	//			break;
	//		}
	//	}
	//	for (int32 i = 0; i < 100; i++)
	//	{
	//		GetTextSize(beseda, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//		if (QuestionTextSize.X < SD.X * 0.7f)
	//		{
	//			tempfontsiz += 0.01f;
	//		}
	//		else
	//		{
	//			break;
	//		}
	//	}
	//	//GetTextSize(beseda2, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//	DrawText(beseda, MyColor, (SD.X - QuestionTextSize.X) / 2.0f, SD.X * 0.125f + QuestionTextSize.Y * 1.0f, HUDFont, tempfontsiz);
	//	}
	//else if (bDrawPurchaseFailed) //restore purchase menu
	//{
	//	AddHitBox(FVector2D(0.0f, 0.0f), SD, "EmptyHitBox", false); //empty hit box so we dont click anything in the level
	//	DrawTexture(GreenLayer, SD.X * 0.05f, SD.X * 0.1f, SD.X * 0.9f, SD.Y - SD.X * 0.2f, 0.0f, 0.25f, 1.0f, 0.75f);
	//	FVector2D IconSizeR(FVector2D(SD.X / 16 * 10 / 6, SD.X / 16 * 10 / 6));
	//	float IconYPos = SD.X * 0.1f + (SD.Y - SD.X * 0.2f) * 0.75f - IconSizeR.X / 2;

	//	DrawTexture(HUDbuttons1b, SD.X * 0.5f - IconSizeR.X / 2.0f, IconYPos, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.75f, 0.5f, 0.25f, 0.25f);
	//	AddHitBox(FVector2D(SD.X * 0.5f - IconSizeR.X / 2.0f, IconYPos), IconSizeR, "ConfirmFail", false);
	//	float tempfontsiz = 1.0;
	//	FVector2D QuestionTextSize;
	//	FString beseda = ScreenTexts[23]; // TEXT("Restoring purchase failed.")
	//	for (int32 i = 0; i < 100; i++)
	//	{
	//		GetTextSize(beseda, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//		if (QuestionTextSize.X > SD.X * 0.85f)
	//		{
	//			tempfontsiz -= 0.01f;
	//		}
	//		else
	//		{
	//			break;
	//		}
	//	}
	//	for (int32 i = 0; i < 100; i++)
	//	{
	//		GetTextSize(beseda, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//		if (QuestionTextSize.X < SD.X * 0.7f)
	//		{
	//			tempfontsiz += 0.01f;
	//		}
	//		else
	//		{
	//			break;
	//		}
	//	}
	//	DrawText(beseda, MyColor, (SD.X - QuestionTextSize.X) / 2.0f, SD.X * 0.125f + QuestionTextSize.Y * 1.0f, HUDFont, tempfontsiz);
	//	//DrawText(FailedMessage, MyColor, (SD.X - QuestionTextSize.X) / 2.0f, SD.X * 0.125f + QuestionTextSize.Y * 2.0f, HUDFont, tempfontsiz);
	//	}
	//else if (bDrawRestoreFailed) //restore purchase menu
	//{
	//	AddHitBox(FVector2D(0.0f, 0.0f), SD, "EmptyHitBox", false); //empty hit box so we dont click anything in the level
	//	DrawTexture(GreenLayer, SD.X * 0.05f, SD.X * 0.1f, SD.X * 0.9f, SD.Y - SD.X * 0.2f, 0.0f, 0.25f, 1.0f, 0.75f);
	//	FVector2D IconSizeR(FVector2D(SD.X / 16 * 10 / 6, SD.X / 16 * 10 / 6));
	//	float IconYPos = SD.X * 0.1f + (SD.Y - SD.X * 0.2f) * 0.75f - IconSizeR.X / 2;

	//	DrawTexture(HUDbuttons1b, SD.X * 0.5f - IconSizeR.X / 2.0f, IconYPos, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.75f, 0.5f, 0.25f, 0.25f);
	//	AddHitBox(FVector2D(SD.X * 0.5f - IconSizeR.X / 2.0f, IconYPos), IconSizeR, "ConfirmFail", false);
	//	float tempfontsiz = 1.0;
	//	FVector2D QuestionTextSize;

	//	FString beseda = ScreenTexts[24]; // TEXT("Purchase completed, thank you.")
	//	FString beseda2 = ScreenTexts[25];
	//	/*							  FString beseda3 = ScreenTexts[20];

	//	FString LongerWord;

	//	if (beseda2.Len() > beseda3.Len())
	//	{
	//	LongerWord = beseda2;
	//	}
	//	else
	//	{
	//	LongerWord = beseda3;
	//	}*/

	//	for (int32 i = 0; i < 100; i++)
	//	{
	//		GetTextSize(beseda2, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//		if (QuestionTextSize.X > SD.X * 0.85f)
	//		{
	//			tempfontsiz -= 0.01f;
	//		}
	//		else
	//		{
	//			break;
	//		}
	//	}
	//	for (int32 i = 0; i < 100; i++)
	//	{
	//		GetTextSize(beseda2, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//		if (QuestionTextSize.X < SD.X * 0.7f)
	//		{
	//			tempfontsiz += 0.01f;
	//		}
	//		else
	//		{
	//			break;
	//		}
	//	}
	//	GetTextSize(beseda, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//	DrawText(beseda, MyColor, (SD.X - QuestionTextSize.X) / 2.0f, SD.X * 0.125f + QuestionTextSize.Y * 0.8f, HUDFont, tempfontsiz);
	//	GetTextSize(beseda2, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//	DrawText(beseda2, MyColor, (SD.X - QuestionTextSize.X) / 2.0f, SD.X * 0.125f + QuestionTextSize.Y * 2.3f, HUDFont, tempfontsiz);
	//	//DrawText(FailedMessage, MyColor, (SD.X - QuestionTextSize.X) / 2.0f, SD.X * 0.125f + QuestionTextSize.Y * 2.0f, HUDFont, tempfontsiz);
	//	}
	//else if (bDrawPleaseWait) //restore purchase menu
	//{
	//	AddHitBox(FVector2D(0.0f, 0.0f), SD, "EmptyHitBox", false); //empty hit box so we dont click anything in the level
	//	DrawTexture(GreenLayer, SD.X * 0.05f, SD.X * 0.1f, SD.X * 0.9f, SD.Y - SD.X * 0.2f, 0.0f, 0.25f, 1.0f, 0.75f);

	//	float tempfontsiz = 1.0;
	//	FVector2D QuestionTextSize;
	//	FString beseda = ScreenTexts[27];

	//	for (int32 i = 0; i < 100; i++)
	//	{
	//		GetTextSize(beseda, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//		if (QuestionTextSize.X > SD.X * 0.85f)
	//		{
	//			tempfontsiz -= 0.01f;
	//		}
	//		else
	//		{
	//			break;
	//		}
	//	}
	//	for (int32 i = 0; i < 100; i++)
	//	{
	//		GetTextSize(beseda, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//		if (QuestionTextSize.X < SD.X * 0.7f)
	//		{
	//			tempfontsiz += 0.01f;
	//		}
	//		else
	//		{
	//			break;
	//		}
	//	}
	//	GetTextSize(beseda, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//	DrawText(beseda, MyColor, (SD.X - QuestionTextSize.X) / 2.0f, (SD.Y - QuestionTextSize.Y) / 2.0f, HUDFont, tempfontsiz);
	//	}
	//else if (bDrawAskUser) //restore purchase menu 
	//{
	//	AddHitBox(FVector2D(0.0f, 0.0f), SD, "EmptyHitBox", false); //empty hit box so we dont click anything in the level
	//	//DrawTexture(GreenLayer, SD.X / 16 * 8 - SD.X / 16 * 10 / 2, SD.X / 16 * 8 / 2.9f , SD.X / 16 * 10, SD.X / 16 * 4, 0.0f, 0.25f, 1.0f, 0.75f);
	//	DrawTexture(GreenLayer, SD.X * 0.05f, SD.X * 0.1f, SD.X * 0.9f, SD.Y - SD.X * 0.2f, 0.0f, 0.25f, 1.0f, 0.75f);

	//	FVector2D IconSizeR(FVector2D(SD.X / 16 * 10 / 6, SD.X / 16 * 10 / 6));
	//	//float IconYPos = SD.X / 16 * 8 / 2; //SD.X * 3 / 8

	//	float IconYPos = SD.X * 0.1f + (SD.Y - SD.X * 0.2f) * 0.75f - IconSizeR.X / 2;

	//	//DrawTexture(HUDbuttons1b, SD.X * 0.25f - IconSizeR.X / 2.0f, IconYPos, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.75f, 0.5f, 0.25f, 0.25f);
	//	DrawTexture(Buttons2, SD.X * 0.25f - IconSizeR.X / 2.0f, IconYPos, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.25f, 0.0f, 0.25f, 0.25f);
	//	AddHitBox(FVector2D(SD.X * 0.25f - IconSizeR.X / 2.0f, IconYPos), IconSizeR, "Disable", false);

	//	/*DrawTexture(HUDbuttonsBuy, SD.X * 0.5f - IconSizeR.X / 2.0f, IconYPos, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.5f, 0.0f, 0.5f, 1.0f);
	//	AddHitBox(FVector2D(SD.X * 0.5f - IconSizeR.X / 2.0f, IconYPos), IconSizeR, "RestorePurch", false);*/

	//	DrawTexture(Buttons2, SD.X * 0.75f - IconSizeR.X / 2.0f, IconYPos, (float&)IconSizeR.X, (float&)IconSizeR.Y, 0.5f, 0.0f, 0.25f, 0.25f);
	//	AddHitBox(FVector2D(SD.X * 0.75f - IconSizeR.X / 2.0f, IconYPos), IconSizeR, "Enable", false);

	//	float tempfontsiz = 1.0;
	//	FVector2D QuestionTextSize;
	//	int32 df = 28;
	//	if (PLATFORM_IOS)
	//	{
	//		////uncomment31fs:GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red, TEXT("running PLATFORM_IOS"));
	//		df = 28;
	//	}
	//	else if (PLATFORM_ANDROID)
	//	{
	//		////uncomment31fs:GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red, TEXT("running PLATFORM_ANDROID!"));
	//		df = 29;
	//	}
	//	else if (PLATFORM_WINDOWS)
	//	{
	//		////uncomment31fs:GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red, TEXT("running PLATFORM_WINDOWS!"));
	//		df = 29;
	//	}

	//	FString beseda = ScreenTexts[df]; // [28]- game center // [29] GooglePlay game services
	//	for (int32 i = 0; i < 100; i++)
	//	{
	//		GetTextSize(beseda, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//		if (QuestionTextSize.X > SD.X * 0.8f)
	//		{
	//			tempfontsiz -= 0.01f;
	//		}
	//		else
	//		{
	//			break;
	//		}
	//	}
	//	for (int32 i = 0; i < 100; i++)
	//	{
	//		GetTextSize(beseda, (float&)QuestionTextSize.X, (float&)QuestionTextSize.Y, HUDFont, tempfontsiz);
	//		if (QuestionTextSize.X < SD.X * 0.6f)
	//		{
	//			tempfontsiz += 0.01f;
	//		}
	//		else
	//		{
	//			break;
	//		}
	//	}
	//	DrawText(beseda, MyColor, (SD.X - QuestionTextSize.X) / 2.0f, SD.X * 0.125f + QuestionTextSize.Y * 0.75f, HUDFont, tempfontsiz);
	//	}
#pragma endregion TODOImplementStuff


}

void AMainMenuHUD::NotifyHitBoxClick(FName BoxName)
{
	//UE_LOG(LogTemp, Warning, TEXT("NotifyHitBoxClick"));
	UE_LOG(LogTemp, Warning, TEXT("Clicked BoxName: '%s'"), *BoxName.ToString());
	UE_LOG(LogTemp, Warning, TEXT("CurrentScreen: %s | BoxName: %s"),
		*UEnum::GetValueAsString(CurrentScreen),
		*BoxName.ToString());
	if (CurrentScreen == EJumpyFrogsDrawScreen::LevelTypes)
	{
		if (BoxName == "Back")
		{
			CurrentScreen = EJumpyFrogsDrawScreen::StartMenu;
			return;
		}
		else if (BoxName == FName("Classic"))
		{
			LevelType = ELevelType::Classic;
			UE_LOG(LogTemp, Warning, TEXT("LevelType = Classic"));
			DeltaLevel = 0;	
		}
		else if (BoxName == FName("Teleporters"))
		{			
			UE_LOG(LogTemp, Warning, TEXT("LevelType = Teleporters"));
			LevelType = ELevelType::Teleporters;
			DeltaLevel = 100;
		}
		else if (BoxName == FName("Wizards"))
		{			
			UE_LOG(LogTemp, Warning, TEXT("LevelType = Wizard"));
			LevelType = ELevelType::Wizards;
			DeltaLevel = 200;
		}
		else if (BoxName == FName("TeleportWizards"))
		{			
			UE_LOG(LogTemp, Warning, TEXT("LevelType = TeleporWizard"));
			LevelType = ELevelType::TeleportWizards;
			DeltaLevel = 300;
		}
		CurrentScreen = EJumpyFrogsDrawScreen::LevelSelect;
		UE_LOG(LogTemp, Warning, TEXT("LevelType: %s"),*UEnum::GetValueAsString(LevelType));
		//UE_LOG(LogTemp, Warning, TEXT("LevelType: % s"), *LevelType.ToString());
	}
	else if (CurrentScreen == EJumpyFrogsDrawScreen::StartMenu)
	{
		if (BoxName == FName("Play"))
		{
			CurrentScreen = EJumpyFrogsDrawScreen::LevelTypes;
			LevelSelect = ELevelSelectScreen::OneToTwelve;
		}
		else if (BoxName == FName("SwissKnife"))
		{
			bSwissKnife = !bSwissKnife;
		}
		else if (BoxName == FName("Credits"))
		{
			CurrentScreen = EJumpyFrogsDrawScreen::Credits;
		}
		else if (BoxName == FName("SoundOnOff"))
		{
			TurnSoundOnOff();
		}
		else if (BoxName == FName("ResetGame"))
		{
			CurrentScreen = EJumpyFrogsDrawScreen::ResetConfirmation;
		}
		else if (BoxName == FName("Leaderboard"))
		{
			{
				ShowLeaderboard();
			}
		}
		else if (BoxName == FName("Language"))
		{
			CurrentScreen = EJumpyFrogsDrawScreen::Language;
		}
		else if (BoxName == FName("Library"))
		{
			CurrentScreen = EJumpyFrogsDrawScreen::Library;
			LoadTheTips();
			FontScale = 1.0f;

			if (GEngine && GEngine->GameViewport)
			{
				FrogFactsWidget = SNew(SFrogFacts).OwningHUD(this);
				GEngine->GameViewport->AddViewportWidgetContent(SAssignNew(FrogFactsContainer, SWeakWidget).PossiblyNullContent(FrogFactsWidget.ToSharedRef()));
				UpdateFrogFact();
			}
		}
		else if (BoxName == FName("Achievements"))
		{
			
			ShowAchievements();
			
		}
		else if (BoxName == FName("SocialMedia"))
		{
			bSocialMedia = !bSocialMedia;

		}
		else if (BoxName == FName("AskUser"))
		{
			CurrentScreen = EJumpyFrogsDrawScreen::ResetConfirmation;
		}
		if (bSocialMedia)
		{
			if (BoxName == FName("Facebook"))
			{
				FPlatformProcess::LaunchURL(TEXT("https://www.facebook.com/Jumpy-Frogs-315368245153704/"), NULL, NULL);
			}
			else if (BoxName == FName("Friends"))
			{
				//uncomment31fs:GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, TEXT(" Friends clicked ..."));
				//UndoFrGgAnlytcs::]RecordGoogleScreen("CurrentScreen == EJumpyFrogsDrawScreen::StartMenu-Friends clicked");
				//InvFriends();
			}
			else if (BoxName == FName("FbPage"))
			{
				//uncomment31fs:GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, TEXT(" FbPage clicked ..."));
				FPlatformProcess::LaunchURL(TEXT("https://www.facebook.com/Jumpy-Frogs-315368245153704/"), NULL, NULL);
				//UndoFrGgAnlytcs::]RecordGoogleScreen("CurrentScreen == EJumpyFrogsDrawScreen::StartMenu-FbPage clicked");
				//FbPage();

			}
			else if (BoxName == FName("Tweeter"))
			{
				//uncomment31fs:GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, TEXT(" Tweeter clicked ..."));
				FPlatformProcess::LaunchURL(TEXT("https://twitter.com/jumpyfrogs"), NULL, NULL);
			}
			else if (BoxName == FName("Instagram"))
			{
				FPlatformProcess::LaunchURL(TEXT("https://www.instagram.com/jumpyfrogs/"), NULL, NULL);
			}
			else if (BoxName == FName("Youtube"))
			{
				FPlatformProcess::LaunchURL(TEXT("https://www.youtube.com/channel/UCUSj8kN6VlLyK5tLH1aKAsg"), NULL, NULL);
			}
		}

		}
	else if (CurrentScreen == EJumpyFrogsDrawScreen::Language)
	{
		if (BoxName == FName("0"))
		{
			HUDFont = JFont;
			FlagUVPos.X = 0.0f;
			SelLang = 0;
		}
		else if (BoxName == FName("1"))
		{
			HUDFont = JFont;
			FlagUVPos.X = 0.25f;
			SelLang = 1;
		}
		else if (BoxName == FName("2"))
		{
			HUDFont = JFont;
			FlagUVPos.X = 0.5f;
			SelLang = 2;
		}
		else if (BoxName == FName("3"))
		{
			CurrentScreen = EJumpyFrogsDrawScreen::ChineseType;
			return;
		}
		CurrentScreen = EJumpyFrogsDrawScreen::StartMenu;
		bSwissKnife = false;
		LoadScreenTexts();
		SaveLanguage();
	}
	else if (CurrentScreen == EJumpyFrogsDrawScreen::ChineseType)
	{
		if (BoxName == FName("Tradi"))
		{
			HUDFont = ChineseFont;
			//Language = "TraditionalChinese";
			FlagUVPos.X = 0.75f;
			FlagUVPos.Y = 0.0f;
			SelLang = 4;
		}
		else if (BoxName == FName("Simpl"))
		{
			HUDFont = ChineseFont;
			//Language = "SimplifiedChinese";
			FlagUVPos.X = 0.75f;
			FlagUVPos.Y = 0.0f;
			SelLang = 3;
		}
		bSwissKnife = false;
		CurrentScreen = EJumpyFrogsDrawScreen::StartMenu;
		LoadScreenTexts();
		SaveLanguage();
		}
	else if (CurrentScreen == EJumpyFrogsDrawScreen::Library)
	{
		if (BoxName == FName("NextTip"))
		{
			TipsIndex++;
			UpdateFrogFact();
		}
		else if (BoxName == FName("PrevTip"))
		{
			TipsIndex--;
			UpdateFrogFact();
		}
		else if (BoxName == FName("plusten"))
		{
			TipsIndex += 10;
			UpdateFrogFact();
		}
		else if (BoxName == FName("minusten"))
		{
			TipsIndex -= 10;
			UpdateFrogFact();
					}
		else if (BoxName == FName("sound"))
		{
			TurnSoundOnOff();
		}
		else if (BoxName == FName("Close"))
		{
			CurrentScreen = EJumpyFrogsDrawScreen::StartMenu;
			if (GEngine && GEngine->GameViewport && FrogFactsContainer.IsValid())
			{
				GEngine->GameViewport->RemoveViewportWidgetContent(FrogFactsContainer.ToSharedRef());
				FrogFactsContainer.Reset();
				FrogFactsWidget.Reset(); // optional, also release the SFrogFacts shared pointer
			}
		}
	}
	else if (CurrentScreen == EJumpyFrogsDrawScreen::LevelSelect)
	{
		if (LevelSelect == ELevelSelectScreen::OneToTwelve)
		{
			int32 Lev = FCString::Atoi(*BoxName.ToString());
			if (BoxName == FName("Back"))
			{
				CurrentScreen = EJumpyFrogsDrawScreen::LevelTypes;
				LevelSelect = ELevelSelectScreen::OneToTwelve;
			}
			else if (Lev > 0 && Lev < 13)
			{
				CurrentLevel = Lev + DeltaLevel;
				LoadLevel();
			}
			else if (BoxName == FName("NextPage"))
			{
				LevelSelect = ELevelSelectScreen::ThirteenToTwentyFour;
			}
		}
		else if (LevelSelect == ELevelSelectScreen::ThirteenToTwentyFour)
		{
			int32 Lev = FCString::Atoi(*BoxName.ToString());
			if (BoxName == FName("Back"))
			{
				CurrentScreen = EJumpyFrogsDrawScreen::LevelTypes;
				LevelSelect = ELevelSelectScreen::OneToTwelve;
			}
			else if (Lev > 12 && Lev < 25)
			{
				CurrentLevel = Lev + DeltaLevel;
				LoadLevel();
			}
			else if (BoxName == FName("NextPage"))
			{
				LevelSelect = ELevelSelectScreen::TwentyFiveToThirtySix;
			}
			else if (BoxName == FName("PrevPage"))
			{
				LevelSelect = ELevelSelectScreen::OneToTwelve;
			}
		}
		else if (LevelSelect == ELevelSelectScreen::TwentyFiveToThirtySix)
		{
			int32 Lev = FCString::Atoi(*BoxName.ToString());
			if (BoxName == FName("Back"))
			{
				CurrentScreen = EJumpyFrogsDrawScreen::LevelTypes;
				LevelSelect = ELevelSelectScreen::OneToTwelve;
			}
			else if (Lev > 24 && Lev < 37)
			{
				CurrentLevel = Lev + DeltaLevel;
				LoadLevel();
			}
			else if (BoxName == FName("NextPage"))
			{
				LevelSelect = ELevelSelectScreen::ThirtySevenToFourthyEight;
			}
			else if (BoxName == FName("PrevPage"))
			{
				LevelSelect = ELevelSelectScreen::ThirteenToTwentyFour;
			}
		}
		else if (LevelSelect == ELevelSelectScreen::ThirtySevenToFourthyEight)
		{
			int32 Lev = FCString::Atoi(*BoxName.ToString());
			if (BoxName == FName("Back"))
			{
				CurrentScreen = EJumpyFrogsDrawScreen::LevelTypes;
				LevelSelect = ELevelSelectScreen::OneToTwelve;
			}
			else if (Lev > 35 && Lev < 41)
			{
				CurrentLevel = Lev + DeltaLevel;
				//SaveVarsBeforeMapLoad();
				LoadLevel();
			}
			else if (BoxName == FName("PrevPage"))
			{
				LevelSelect = ELevelSelectScreen::TwentyFiveToThirtySix;
			}
		}
	}
	else if (CurrentScreen == EJumpyFrogsDrawScreen::Credits)
	{
		if (BoxName == FName("CreditsHitBox"))
		{
			CurrentScreen = EJumpyFrogsDrawScreen::StartMenu;
		}
	}
	else if (CurrentScreen == EJumpyFrogsDrawScreen::ResetConfirmation)
	{
		if (BoxName == FName("Yes"))
		{
			CurrentScreen = EJumpyFrogsDrawScreen::Reset2ndConfirmation;
		}
		else if (BoxName == FName("No"))
		{
			CurrentScreen = EJumpyFrogsDrawScreen::StartMenu;
			//bSwissKnife = false;
		}
	}
	else if (CurrentScreen == EJumpyFrogsDrawScreen::Reset2ndConfirmation)
	{
		if (BoxName == FName("Yes"))
		{
			CurrentScreen = EJumpyFrogsDrawScreen::StartMenu;
			//bSwissKnife = false;
			//reset Game data //TODO:reset Game data 
		}
		else if (BoxName == FName("No"))
		{
			CurrentScreen = EJumpyFrogsDrawScreen::StartMenu;
			//bSwissKnife = false;
		}
	}
}
void AMainMenuHUD::SaveLanguage()
{
	if (UObject* GM = (UObject*)GetWorld()->GetAuthGameMode())
	{
		if (GM->Implements<UMenuGameModeInterface>())
		{
			//GameModeReference->PlayerLocation.Y = 777.7f; //TODO: check this 777.7 location shit when saving, its used to chech in app purchases 
		/*	if (IMenuGameModeInterface::Execute_SaveLanguage(GM))
			{
				UE_LOG(LogTemp, Warning, TEXT("SaveLanguage executed, all is ok."));
				LoadTheTips();
			}
			else*/
			{
				UE_LOG(LogTemp, Warning, TEXT("SaveLanguage ERROR: Language WAS NOT SAVED."));
			}
		}
	}
}

void AMainMenuHUD::LoadScreenTexts()
{
	TArray<FScreenTextData*> ScrTextsList;

	ScreenTextDataTable->GetAllRows<FScreenTextData>("Some Debug Message String if Fails", ScrTextsList);

	ScreenTexts.Reset();
	ScreenTexts.Add(ScrTextsList[SelLang]->LevelStr);
	ScreenTexts.Add(ScrTextsList[SelLang]->FailedStr);
	ScreenTexts.Add(ScrTextsList[SelLang]->CompleteStr);
	ScreenTexts.Add(ScrTextsList[SelLang]->UnlockedStr);
	ScreenTexts.Add(ScrTextsList[SelLang]->LevScoreStr);
	ScreenTexts.Add(ScrTextsList[SelLang]->TimeBonStr);
	ScreenTexts.Add(ScrTextsList[SelLang]->TotScoreStr);
	ScreenTexts.Add(ScrTextsList[SelLang]->RatingStr);
	ScreenTexts.Add(ScrTextsList[SelLang]->AchUnlockStr);
	ScreenTexts.Add(ScrTextsList[SelLang]->TipUnlockStr);
	ScreenTexts.Add(ScrTextsList[SelLang]->ResetStr);
	ScreenTexts.Add(ScrTextsList[SelLang]->SureStr);
	ScreenTexts.Add(ScrTextsList[SelLang]->BuyStr);
	ScreenTexts.Add(ScrTextsList[SelLang]->Buy2Str);
	ScreenTexts.Add(ScrTextsList[SelLang]->Buy3Str);
	ScreenTexts.Add(ScrTextsList[SelLang]->BuyConfirm);
	ScreenTexts.Add(ScrTextsList[SelLang]->BuyConfirm2);
	ScreenTexts.Add(ScrTextsList[SelLang]->BuyConfirm3);
	ScreenTexts.Add(ScrTextsList[SelLang]->RestorePurch);
	ScreenTexts.Add(ScrTextsList[SelLang]->RestorePurch2);
	ScreenTexts.Add(ScrTextsList[SelLang]->RestorePurch3);
	ScreenTexts.Add(ScrTextsList[SelLang]->Price);
	ScreenTexts.Add(ScrTextsList[SelLang]->Thanks);
	ScreenTexts.Add(ScrTextsList[SelLang]->Failed);
	ScreenTexts.Add(ScrTextsList[SelLang]->Failed2);
	ScreenTexts.Add(ScrTextsList[SelLang]->Failed3);
	ScreenTexts.Add(ScrTextsList[SelLang]->Restored);
	ScreenTexts.Add(ScrTextsList[SelLang]->Wait);
	ScreenTexts.Add(ScrTextsList[SelLang]->Askios);
	ScreenTexts.Add(ScrTextsList[SelLang]->AskAndroid);

	TArray<FAchText*> FAchTextsList;
	AchDT->GetAllRows<FAchText>("Some Debug Message String if Fails", FAchTextsList);
	AchievTexts.Reset();
	AchievTexts.Add(FAchTextsList[SelLang]->First);
	AchievTexts.Add(FAchTextsList[SelLang]->Second);
	AchievTexts.Add(FAchTextsList[SelLang]->Third);
	AchievTexts.Add(FAchTextsList[SelLang]->Fourth);
	AchievTexts.Add(FAchTextsList[SelLang]->Fifth);
	AchievTexts.Add(FAchTextsList[SelLang]->Sixth);
	AchievTexts.Add(FAchTextsList[SelLang]->Seven);
	AchievTexts.Add(FAchTextsList[SelLang]->Eight);
	AchievTexts.Add(FAchTextsList[SelLang]->Nine);
	AchievTexts.Add(FAchTextsList[SelLang]->Ten);
	AchievTexts.Add(FAchTextsList[SelLang]->Eleven);
	AchievTexts.Add(FAchTextsList[SelLang]->Twelwe);
	AchievTexts.Add(FAchTextsList[SelLang]->Thirteen);
	AchievTexts.Add(FAchTextsList[SelLang]->Fourteen);
	AchievTexts.Add(FAchTextsList[SelLang]->Fifteen);
	AchievTexts.Add(FAchTextsList[SelLang]->Sixteen);
}

void AMainMenuHUD::UpdateFrogFact()
{
	if (TipsIndex > 121) { TipsIndex = 121; }
	else if (TipsIndex < 1) { TipsIndex = 0; }

	if (FrogFactsWidget.IsValid())
	{
		FrogFactsWidget->SetFactText(FText::FromString(TheTipsArray[TipsIndex]), FText::FromString(FString::FromInt(TipsIndex + 1) + "/" + FString::FromInt(TheTipsArray.Num())), SelLang == 3 || SelLang == 4);
		//FrogFactsWidget->SetFactText(LOCTEXT("NewFact", "Here is a new frog fact!"));
	}
}

void AMainMenuHUD::LoadLevel()
{
	if (UObject* GM = (UObject*)GetWorld()->GetAuthGameMode())
	{
		if (GM->Implements<UMenuGameModeInterface>())
		{
			IMenuGameModeInterface::Execute_LoadLevel(GM);
		}
	}
}
void AMainMenuHUD::TurnSoundOnOff()
{
	//UJumpyFrogsGameInstance* GameInstanceReference = (UJumpyFrogsGameInstance*)GetWorld()->GetGameInstance();
	bSoundOn = !bSoundOn;
}


void AMainMenuHUD::LoadTheTips()
{
	int32 Max;
	TheTipsArray.Reset();
	class UJumpyFrogsGameInstance* GameInstanceReference = (UJumpyFrogsGameInstance*)GetWorld()->GetGameInstance();
	if (SelLang == 0 || SelLang == 1)
	{
		if (!IsValid(LibDataTable))
		{
			UE_LOG(LogTemp, Error, TEXT("LibDataTable is invalid!"));
			return;
		}
		TArray<FLibraryData*> LibTipsList;
		LibDataTable->GetAllRows<FLibraryData>("loading english DataTable", LibTipsList);
		Max = LibTipsList.Num();
		for (int32 i = 0; i < Max; i++)
		{
			TheTipsArray.Add(LibTipsList[i]->English);
		}
	}
	else if (SelLang == 2)
	{
		if (!IsValid(LibDataTableSlovenian))
		{
			UE_LOG(LogTemp, Error, TEXT("LibDataTableSlovenian is invalid!"));
			return;
		}
		TArray<FLibraryData*> LibSlovenianTipsList;
		LibDataTableSlovenian->GetAllRows<FLibraryData>("loading Slovenian DataTable", LibSlovenianTipsList);
		Max = LibSlovenianTipsList.Num();
		for (int32 i = 0; i < Max; i++)
		{
			TheTipsArray.Add(LibSlovenianTipsList[i]->English);
		}
	}
	else if (SelLang == 3)//Simplified chinese
	{
		//HUDFont = ChineseFont;
		if (!IsValid(LibDataTableChinese))
		{
			UE_LOG(LogTemp, Error, TEXT("LibDataTableChinese is invalid!"));
			return;
		}
		TArray<FLibraryData*> LibChineseTipsList; //simplified chinese
		LibDataTableChinese->GetAllRows<FLibraryData>("loading simplified Chinese DataTable", LibChineseTipsList);
		Max = LibChineseTipsList.Num();
		for (int32 i = 0; i < Max; i++)
		{
			TheTipsArray.Add(LibChineseTipsList[i]->English);
		}
	}
	else if (SelLang == 4) //traditional chinese
	{
		//HUDFont = ChineseFont;
		if (!IsValid(LibDataTableTrChinese))
		{
			UE_LOG(LogTemp, Error, TEXT("LibDataTableTrChinese is invalid!"));
			return;
		}
		TArray<FLibraryData*> LibChineseTipsList;
		LibDataTableTrChinese->GetAllRows<FLibraryData>("loading Traditional Chinese DataTable", LibChineseTipsList);
		Max = LibChineseTipsList.Num();
		for (int32 i = 0; i < Max; i++)
		{
			TheTipsArray.Add(LibChineseTipsList[i]->English);
		}
	}
}

void AMainMenuHUD::LoadTextsAtStart()
{
	HUDFont = SelLang == 3 || SelLang == 4 ? ChineseFont : JFont;
	LoadRatingLimits();
	LoadScrOff();
	//class UJumpyFrogsGameInstance* GameInstanceReference = (UJumpyFrogsGameInstance*)GetWorld()->GetGameInstance();
	//LoadScreenTexts(GameInstanceReference->SelLang);
	//HighScoreArray.Init(0, 321); // 321 elements, all initialized to 0
	//UnlockedArray.Init(false, 321);
	//for (int32 i = 0; i < 321; ++i)
	//{
	//	HighScoreArray[i] = 0; //Set all levels highscore to 0, then we load in if savefile exists
	//}

	//UnlockedArray[0] = false;
	//for (int32 i = 1; i < 321; ++i)
	//{
	//	UnlockedArray[i] = false; //change to true to make save system work properly
	//}

	//if (UObject* GM = (UObject*)GetWorld()->GetAuthGameMode())
	//{
	//	if (GM->Implements<UGameModeInterface>())
	//	{
	//		UnlockedArray = IGameModeInterface::Execute_GetUnlockedArray(GM);
	//		//HighScoreArray = IGameModeInterface::Execute_GetHighScoreArray(GM);
	//		//PlayTime = IGameModeInterface::Execute_GetPlayTime(GM);
	//		//CurrentLevel = IGameModeInterface::Execute_GetCurrentLevel(GM);
	//		//Score = IGameModeInterface::Execute_GetScore(GM);
	//		//TimeBonus = IGameModeInterface::Execute_GetTimeBonus(GM);

	//		//bBlockClicks = IGameModeInterface::Execute_GetBlockClicks(GM);
	//		//bAchievementUnlocked = IGameModeInterface::Execute_GetAchievementUnlocked(GM);
	//		//bNewLevUnlocked = IGameModeInterface::Execute_GetNewLevUnlocked(GM);
	//		//AchIndex = IGameModeInterface::Execute_GetAchIndex(GM);

	//		//UJumpyFrogsGameInstance* GameInstanceReference = Cast<UJumpyFrogsGameInstance>(GetWorld()->GetGameInstance());
	//		//const int32 SelLang = SelLang;
	//	}
	//}
}
void AMainMenuHUD::LoadScrOff()
{
	//bDrawLoadingScreen = false;
	CurrentScreen = EJumpyFrogsDrawScreen::StartMenu;
	//CurrentScreen == EJumpyFrogsDrawScreen::StartMenu = true;
}
void AMainMenuHUD::LoadRatingLimits()
{
	HS2StarsLimitArray.Reset();
	HS3StarsLimitArray.Reset();
	//GameModeReference->TimeLimitsArray.Reset();
	TArray<FRatingLimitsDT*> RatingLimitsList;

	RatingStarsDT->GetAllRows<FRatingLimitsDT>("Rating stars Data Table failed loading...", RatingLimitsList);
	uint16 Max = RatingLimitsList.Num();
	for (uint16 i = 0; i < Max; i++)
	{
		HS2StarsLimitArray.Add(RatingLimitsList[i]->TwoStars);
		HS3StarsLimitArray.Add(RatingLimitsList[i]->ThreeStars);
		//GameModeReference->TimeLimitsArray.Add(RatingLimitsList[i]->TimeLimit);
	}
}



#pragma region StuffToImplementTODO
//
//void AJumpyFrogsHUD::SavePurchase()
//{
//	if (UObject* GM = (UObject*)GetWorld()->GetAuthGameMode())
//	{
//		if (GM->Implements<UGameModeInterface>())
//		{
//			//GameModeReference->PlayerLocation.Y = 777.7f; //TODO: check this 777.7 location shit when saving, its used to chech in app purchases 
//			if (IGameModeInterface::Execute_SaveGameDataToFile(GM))
//			{
//				bDrawPleaseWait = false;
//				bDrawThankYou = true;
//				UE_LOG(LogTemp, Warning, TEXT("SavePurchase GAME DATA SAVED, all is ok."));
//			}
//			else
//			{
//				UE_LOG(LogTemp, Warning, TEXT("SavePurchase ERROR: GAME DATA WAS NOT SAVED."));
//			}
//		}
//	}
//	/*class UJumpyFrogsGameInstance* GameInstanceReference = (UJumpyFrogsGameInstance*)GetWorld()->GetGameInstance();
//	AJumpyFrogsGameModeBase* GameModeReference = (AJumpyFrogsGameModeBase*)GetWorld()->GetAuthGameMode();*/
//
//	//UndoFrGgAnlytcs::]RecordGoogleEvent("Purchase Completed!", "Language nmbr: " + FString::FromInt(SelLang), "Bought From Level: " + FString::FromInt(GameModeReference->CurrentLevel), GameModeReference->CurrentLevel);
//	//UndoFrGgAnlytcs::]RecordGoogleScreen("Purchase Completed from level: " + FString::FromInt(GameModeReference->CurrentLevel) + "and Language: " + FString::FromInt(SelLang));
//}
//
//void AJumpyFrogsHUD::SaveRestoredPurchase()
//{
//	if (UObject* GM = (UObject*)GetWorld()->GetAuthGameMode())
//	{
//		if (GM->Implements<UGameModeInterface>())
//		{
//			//GameModeReference->PlayerLocation.Y = 777.7f; //TODO: check this 777.7 location shit when saving, its used to chech in app purchases 
//			if (IGameModeInterface::Execute_SaveGameDataToFile(GM))
//			{
//				bDrawPleaseWait = false;
//				bDrawRestoreSuccessful = true;
//				UE_LOG(LogTemp, Warning, TEXT("SaveRestoredPurchase GAME DATA SAVED, all is ok."));
//			}
//			else
//			{
//				UE_LOG(LogTemp, Warning, TEXT("SaveRestoredPurchase ERROR: GAME DATA WAS NOT SAVED."));
//			}
//		}
//	}
//}
//void AJumpyFrogsHUD::PurchaseFailed()
//{
//	bDrawPleaseWait = false;
//	bDrawPurchaseFailed = true;
//}
//void AJumpyFrogsHUD::RestoreFailed(FText OutMessage)
//{
//	bDrawPleaseWait = false;
//	bDrawRestoreFailed = true;
//}
//
//void AJumpyFrogsHUD::ReturnPriceInfo(FString PriceLocalized)
//{
//	Price = PriceLocalized;
//}

#pragma endregion StuffToImplementTODO