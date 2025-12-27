//Source/CardGameCore/Private/UI/HeroCardWidget.cpp

#include "UI/HeroCardWidget.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Engine/Texture2D.h"
#include "Data/HeroData.h"

void UHeroCardWidget::NativeConstruct()
{
    Super::NativeConstruct();
    
    if (SelectButton)
    {
        SelectButton->OnClicked.AddDynamic(this, &UHeroCardWidget::OnCardClicked);
    }
}

void UHeroCardWidget::SetHeroData(UHeroData* InHeroData)
{
    HeroData = InHeroData;
    
    if (!HeroData)
    {
        UE_LOG(LogTemp, Warning, TEXT("HeroData is null in SetHeroData"));
        return;
    }
    
    // Логируем данные для отладки
    UE_LOG(LogTemp, Warning, TEXT("Setting hero data: %s (Health: %d)"), 
        *HeroData->HeroName.ToString(), 
        HeroData->MaxHealth);
    
    // Устанавливаем имя героя
    if (HeroNameText)
    {
        HeroNameText->SetText(HeroData->HeroName);
        UE_LOG(LogTemp, Warning, TEXT("Set HeroName: %s"), *HeroData->HeroName.ToString());
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("HeroNameText is NULL!"));
    }
    
    // Устанавливаем здоровье
    if (HealthText)
    {
        FString HealthStr = FString::Printf(TEXT("HP: %d"), HeroData->MaxHealth);
        HealthText->SetText(FText::FromString(HealthStr));
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("HealthText is NULL!"));
    }
    
    // Устанавливаем портрет
    if (HeroPortrait)
    {
        if (HeroData->Portrait)
        {
            UE_LOG(LogTemp, Warning, TEXT("Portrait found: %s"), *HeroData->Portrait->GetName());
            HeroPortrait->SetBrushFromTexture(HeroData->Portrait);
            HeroPortrait->SetDesiredSizeOverride(FVector2D(128, 128));
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("HeroData->Portrait is NULL"));
            CreateTestPortrait();
        }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("HeroPortrait is NULL!"));
    }
    
    SetVisibility(ESlateVisibility::Visible);
}

void UHeroCardWidget::CreateTestPortrait()
{
    if (!HeroPortrait) return;
    
    FLinearColor RandomColor = FLinearColor::MakeRandomColor();
    FSlateBrush Brush;
    Brush.TintColor = RandomColor;
    Brush.DrawAs = ESlateBrushDrawType::Box;
    
    HeroPortrait->SetBrush(Brush);
    UE_LOG(LogTemp, Warning, TEXT("Created test portrait with color"));
}

UTexture2D* UHeroCardWidget::LoadDefaultPortrait()
{
    static UTexture2D* DefaultTexture = nullptr;
    
    if (!DefaultTexture)
    {
        DefaultTexture = LoadObject<UTexture2D>(nullptr, 
            TEXT("/Engine/EngineResources/DefaultTexture.DefaultTexture"));
            
        if (!DefaultTexture)
        {
            DefaultTexture = LoadObject<UTexture2D>(nullptr,
                TEXT("/Engine/EditorResources/AssetIcons/Texture2D_128"));
        }
    }
    
    return DefaultTexture;
}

void UHeroCardWidget::OnCardClicked()
{
    if (HeroData)
    {
        UE_LOG(LogTemp, Log, TEXT("Hero card clicked: %s"), *HeroData->HeroName.ToString());
        OnHeroSelected.Broadcast(HeroData);
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("HeroData is null on click"));
    }
}