// Source/CardGameCore/Private/UI/CardWidget.cpp
#include "UI/CardWidget.h"
#include "Data/CardData.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

void UCardWidget::SetCardData(UCardData* InCardData)
{
    CardData = InCardData;
    if (!CardData) return;

    // ✅ FSlateBrush без BrushImage (UE5.7)
    if (CardImage)
    {
        FSlateBrush CardBrush;
        CardBrush.DrawAs = ESlateBrushDrawType::Box;
        CardBrush.TintColor = FLinearColor(1.0f, 0.95f, 0.85f, 1.0f);  // Бежевый пергамент
        CardImage->SetBrush(CardBrush);
        
        if (CardData->Artwork)
            CardImage->SetBrushFromTexture(CardData->Artwork);
            
        CardImage->SetDesiredSizeOverride(FVector2D(160, 220));
    }

    // ✅ УПРОЩЁННЫЕ ШРИФТЫ (без путей)
    if (CardNameText)
    {
        CardNameText->SetColorAndOpacity(FSlateColor(FLinearColor(0.95f, 0.75f, 0.3f)));  // Золотой
        CardNameText->SetText(CardData->CardName);
    }

    if (ManaCostText)
    {
        ManaCostText->SetColorAndOpacity(FSlateColor(FLinearColor(0.2f, 0.7f, 1.0f)));  // Синий маны
        ManaCostText->SetText(FText::AsNumber(CardData->ManaCost));
    }

    if (AttackText && CardData->CardType == ECardType::Minion)
    {
        AttackText->SetColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.25f, 0.25f)));  // Красный
        AttackText->SetText(FText::AsNumber(CardData->Attack));
    }
    
    if (HealthText && CardData->CardType == ECardType::Minion)
    {
        HealthText->SetColorAndOpacity(FSlateColor(FLinearColor(0.25f, 1.0f, 0.25f)));  // Зелёный
        HealthText->SetText(FText::AsNumber(CardData->Health));
    }
    if (DescriptionText)
    {
        DescriptionText->SetColorAndOpacity(FSlateColor(FLinearColor(0.9f, 0.85f, 0.7f, 1.0f)));  // Бежевый текст
        DescriptionText->SetText(CardData->Description);  // Предполагаем FText Description в CardData
        DescriptionText->SetAutoWrapText(true);  // Многстрочный текст
    }
}

FText UCardWidget::GetDescription() const
{
    return CardData ? CardData->Description : FText::GetEmpty();
}

// ✅ void NativeOnMouseEnter/Leave (НЕ FReply!)
void UCardWidget::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
    // Hearthstone эффект: лёгкий поворот
    if (CardImage)
    {
        CardImage->SetRenderTransformAngle(2.0f);
        CardImage->SetRenderTransformPivot(FVector2D(0.5f, 0.5f));
    }
    Super::NativeOnMouseEnter(InGeometry, InMouseEvent);
}

void UCardWidget::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
    if (CardImage)
    {
        CardImage->SetRenderTransformAngle(0.0f);
    }
    Super::NativeOnMouseLeave(InMouseEvent);
}
