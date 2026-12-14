// Copyright(c) 2011-2026 Jurij Gantar. All Rights Reserved.


#include "UI/SFrogFacts.h"
//#include "Fonts/SlateFontInfo.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "UnrealClient.h"
#include "GameModes/JumpyFrogsGameState.h"

#define LOCTEXT_NAMESPACE "FactsLibrary"

void SFrogFacts::Construct(const FArguments& InArgs)
{
//	/ Script / Engine.FontFace'/Game/UI/JFont.JFont'
	//int32 FontSize = 80;
	//FSlateFontInfo Font(
	//	FPaths::ProjectDir() / TEXT("Fonts/JFont.ttf"),
	//	//FPaths::ProjectContentDir() / TEXT("../Fonts/JFont.ttf"),
	//	90
	//);
	SetCanTick(true);

	//CurrentFont = FSlateFontInfo(FPaths::ProjectDir() / TEXT("Fonts/JFont.ttf"), 80);
	TSharedPtr<const FCompositeFont> CurrentCompositeFont =
		MakeShared<FCompositeFont>(
			FName(TEXT("JFont")),
			FPaths::ProjectDir() / TEXT("Fonts/JFont.ttf"),
			EFontHinting::Default,
			EFontLoadingPolicy::LazyLoad
		);

	CurrentFont = FSlateFontInfo(CurrentCompositeFont, 80);
	
	CurrentFont.OutlineSettings.OutlineSize = 4;
	CurrentFont.OutlineSettings.OutlineColor = FLinearColor::Black;

	//ChineseFont = FSlateFontInfo(FPaths::ProjectDir() / TEXT("Fonts/DroidSansFallback.ttf"), 80);
	TSharedPtr<const FCompositeFont> ChineseCompositeFont =
		MakeShared<FCompositeFont>(
			FName(TEXT("DroidSansFallback")),
			FPaths::ProjectDir() / TEXT("Fonts/DroidSansFallback.ttf"),
			EFontHinting::Default,
			EFontLoadingPolicy::LazyLoad
		);

	ChineseFont = FSlateFontInfo(ChineseCompositeFont, 80);

	ChineseFont.OutlineSettings.OutlineSize = 2;
	ChineseFont.OutlineSettings.OutlineColor = FLinearColor::Black;
	const FMargin ContentPadding = FMargin(500.f, 300.f);

	DisplayText = LOCTEXT("Library", "The Ornate Horned Frog lives in the rainforests of South America. It is the most aggressive and will attack an animal way larger that itself. They are not poisonous but they are fearless. When they feel threatened they will jump toward the enemy and bite them! When hunting, they prefer to wait for their prey to come to them and will eat other frogs, lizards, mice, and large insects.");
	
	//float MaxTextWidth = 800.f;    // max width in pixels
	//float MaxTextHeight = 400.f;   // optional max height

	FVector2D ScreenSize = GetScreenSize(OffsetPadding);

	FSlateFontInfo FittedFont = FitTextToBox(DisplayText, bChineseFont ? ChineseFont : CurrentFont, ScreenSize.X, ScreenSize.Y);
	
	ChildSlot
		[
			SNew(SOverlay)
			/*	+SOverlay::Slot()
				.HAlign(HAlign_Fill)
				.VAlign(VAlign_Fill)
				[
					SNew(SImage)
						.ColorAndOpacity(FColor::Transparent)
				]*/
			+ SOverlay::Slot()
				.HAlign(HAlign_Fill)
				.VAlign(VAlign_Center)
				[
					SNew(SVerticalBox)
						+ SVerticalBox::Slot()
						[
							SNew(SBox)
								.Padding(FMargin(50.f, 20.f, 50.f, 210.f) + OffsetPadding) // Left=50, Top=20, Right=50, Bottom=0
								//.MaxDesiredWidth(800.f)
								[
									SAssignNew(FactTextBlock, STextBlock)
										.Text(DisplayText)               // initial text
										.Font(FittedFont)                // initial font
										.AutoWrapText(true)              // multi-line
										.ColorAndOpacity(FLinearColor(0.701f, 0.68f, 0.672f, 0.8f)) // initial color
										.ShadowOffset(FVector2D(-3.f, 3.f))
										.ShadowColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.8f))
										//.RenderTransformPivot(FVector2D(3.f, 3.5f))
										//.RenderTransform(FSlateRenderTransform(FVector2D(0.f, 10.f)))
								/*	SNew(STextBlock)
										.Text(DisplayText)
										.Font(FittedFont)
										.AutoWrapText(true)
										.ColorAndOpacity(FLinearColor(0.701f, 0.68f, 0.672f))*/
								]
						]
				]
			+ SOverlay::Slot()
				.HAlign(HAlign_Center)
				.VAlign(VAlign_Bottom)
				.Padding(FMargin(0.f, 0.f, 0.f, 65.f) + OffsetPadding) // 20 px from bottom
				[
					SAssignNew(PageNumberTextBlock, STextBlock)
						.Text(FText::FromString("Test"))
						.Font(CurrentFont) // you can use smaller font if desired
						.ShadowColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.8f))
						.ShadowOffset(FVector2D(-3.f, 3.f))
						.ShadowColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.8f))
				]
				/*+ SOverlay::Slot()
				.HAlign(HAlign_Fill)
				.VAlign(VAlign_Fill)
				.Padding(ContentPadding)
				[
					SNew(SVerticalBox)
						+ SVerticalBox::Slot()
						[
							SNew(STextBlock)
								.Text(TitleText)
						]
				]*/
		];
}

void SFrogFacts::SetFactText(const FText& NewText, const FText& PageNumb, const bool bChinese)
{
	DisplayText = NewText;
	bChineseFont = bChinese;

	UpdateTextBlock();

	if (!PageNumberTextBlock.IsValid())
		return;
	PageNumberTextBlock->SetText(PageNumb);
}
void SFrogFacts::UpdateTextBlock()
{
	if (!FactTextBlock.IsValid())
		return;
	// Get the current viewport size
	
		FVector2D ScreenSize = GetScreenSize(OffsetPadding);

	/*if (true)
	{
		ChineseFont
	}*/
	// Fit the text to the box
	FSlateFontInfo FittedFont = FitTextToBox(DisplayText, bChineseFont ? ChineseFont : CurrentFont, ScreenSize.X, ScreenSize.Y);
	//  Apply the font to the text block
	FactTextBlock->SetText(DisplayText);
	FactTextBlock->SetFont(FittedFont); 
	CurrentOpacity = 0.f;
}
void SFrogFacts::Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime)
{
	CurrentOpacity = FMath::FInterpTo(CurrentOpacity, TargetOpacity, DeltaTime, 5.f);
	FactTextBlock->SetColorAndOpacity(FLinearColor(1, 1, 1, CurrentOpacity));
	CurrentFont.OutlineSettings.OutlineColor.A = CurrentOpacity;
	ChineseFont.OutlineSettings.OutlineColor.A = CurrentOpacity;
}
//FVector2D SFrogFacts::GetScreenSize()
//{
//	if (GEngine && GEngine->GameViewport)
//	{
//		FIntPoint Size = GEngine->GameViewport->Viewport->GetSizeXY();
//		return FVector2D((float)Size.X, (float)Size.Y);
//	}
//	return FVector2D(1920.f, 1080.f); // fallback
//}
FVector2D SFrogFacts::GetScreenSize(FMargin& OutPadding)
{
	
	OutPadding = FMargin(0.f, 0.f, 0.f, 0.f);

	FIntPoint ViewportSize = FIntPoint::ZeroValue; /* get viewport size */;
	FVector2D CanvasSize = FVector2D::ZeroVector;  /* get canvas size */;

	if (GEngine && GEngine->GameViewport)
	{
		if (UWorld* World = GEngine->GameViewport->GetWorld())
		{
			if (AJumpyFrogsGameState* GameState = World->GetGameState<AJumpyFrogsGameState>())
			{
				CanvasSize = GameState->GetLastDrawCanvasSize();
				


			}
		}
		if (GEngine->GameViewport->Viewport)
		{
			ViewportSize = GEngine->GameViewport->Viewport->GetSizeXY();
		}
		/*CanvasSize.X *= 0.7f;
		CanvasSize.Y *= 0.7f;*/

		if (CanvasSize.X > 10.f && CanvasSize.Y > 10.f)
		{
			float OffsetX = ((float)ViewportSize.X - CanvasSize.X) * 0.5;
			float OffsetY = ((float)ViewportSize.Y - CanvasSize.Y);
			OutPadding.Left += OffsetX + 24.f;
			OutPadding.Right += OffsetX + 24.f;
			OutPadding.Bottom += OffsetY;
			return CanvasSize;
		}
		return ViewportSize;
	}
	return FVector2D(1920.f, 1080.f);
}

FSlateFontInfo SFrogFacts::FitTextToBox(const FText& Text, const FSlateFontInfo& BaseFont, float MaxWidth, float MaxHeight, int32 MinFontSize)
{	
	int32 FontSize = BaseFont.Size;
	FSlateFontInfo FontInfo = BaseFont;
	TSharedRef<FSlateFontMeasure> FontMeasure = FSlateApplication::Get().GetRenderer()->GetFontMeasureService();
	
	// Approximate multi-line fitting
	while (FontSize >= MinFontSize)
	{
		FontInfo.Size = FontSize;
		FVector2D TextSize = FontMeasure->Measure(Text, FontInfo);

		// Simple heuristic: if single-line width is larger than MaxWidth, assume it will wrap
		float EstimatedLines = FMath::CeilToFloat(TextSize.X / MaxWidth);
		float EstimatedHeight = EstimatedLines * TextSize.Y * 1.5f;

		if (TextSize.X <= MaxWidth || EstimatedHeight <= MaxHeight)
			break;

		FontSize--;
	}
	return FontInfo;
}

#undef LOCTEXT_NAMESPACE

