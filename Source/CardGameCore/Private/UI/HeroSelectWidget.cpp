//Source/CardGameCore/Private/UI/HeroSelectWidget.cpp
#include "UI/HeroSelectWidget.h"
#include "Game/CardGameInstance.h"
#include "UI/HeroCardWidget.h"
#include "Components/UniformGridPanel.h"
#include "Components/UniformGridSlot.h"
#include "Kismet/GameplayStatics.h"

UHeroSelectWidget::UHeroSelectWidget(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
    , HeroGrid(nullptr)
    , HeroCardWidgetClass(nullptr)
    , SelectedHero(nullptr)
{
}

void UHeroSelectWidget::NativeConstruct()
{
    UE_LOG(LogTemp, Warning, TEXT("=== HeroSelectWidget::NativeConstruct() ==="));
    Super::NativeConstruct();
    
    // ✅ ПРИВЯЗЫВАЕМ КНОПКУ START GAME (C++ стиль!)
    if (StartGameButton)
    {
        StartGameButton->OnClicked.AddDynamic(this, &UHeroSelectWidget::StartGameWithSelectedHero);
        UE_LOG(LogTemp, Warning, TEXT("✅ StartGameButton BOUND IN C++!"));
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("❌ StartGameButton NULL! Проверь BindWidget в WBP_HeroSelect_BP"));
    }
    
    PopulateHeroCards();
}

void UHeroSelectWidget::PopulateHeroCards()
{
    UE_LOG(LogTemp, Warning, TEXT("🔍🔍🔍 DIAGNOSTICS START 🔍🔍🔍"));
    
    UCardGameInstance* GI = Cast<UCardGameInstance>(GetGameInstance());
    if (GI)
    {
        UE_LOG(LogTemp, Warning, TEXT("✅ CardGameInstance FOUND"));
        UE_LOG(LogTemp, Warning, TEXT("AvailableHeroes count: %d"), GI->AvailableHeroes.Num());
        
        for (int i = 0; i < GI->AvailableHeroes.Num(); i++)
        {
            if (UHeroData* Data = GI->AvailableHeroes[i])
            {
                UE_LOG(LogTemp, Warning, TEXT("  Hero[%d]: %s"), 
                    i, *Data->HeroName.ToString());
            }
        }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("❌ CardGameInstance NOT FOUND!"));
        return;
    }

    UCardGameInstance* GameInstance = GetCardGameInstance();
    if (!GameInstance)
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to get GameInstance"));
        return;
    }
    
    if (!HeroGrid)
    {
        UE_LOG(LogTemp, Error, TEXT("HeroGrid not found!"));
        return;
    }
    
    if (!HeroCardWidgetClass)
    {
        HeroCardWidgetClass = LoadClass<UUserWidget>(nullptr, 
            TEXT("/Game/UI/HeroCards/WBP_HeroCard_BP.WBP_HeroCard_BP_C"));
        
        if (!HeroCardWidgetClass)
        {
            HeroCardWidgetClass = LoadClass<UUserWidget>(nullptr, 
                TEXT("/Game/UI/HeroCards/WBP_HeroCard_BP"));
        }
        
        if (HeroCardWidgetClass)
        {
            UE_LOG(LogTemp, Warning, TEXT("Auto-set HeroCardWidgetClass to: %s"), 
                *HeroCardWidgetClass->GetName());
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("CRITICAL: Cannot load WBP_HeroCard_BP"));
            return;
        }
    }
    
    HeroGrid->ClearChildren();
    
    int32 ColumnCount = 3;
    int32 HeroCount = GameInstance->AvailableHeroes.Num();
    
    UE_LOG(LogTemp, Log, TEXT("Creating %d hero cards"), HeroCount);
    
    for (int32 i = 0; i < HeroCount; i++)
    {
        UHeroData* HeroData = GameInstance->AvailableHeroes[i];
        if (!HeroData)
        {
            UE_LOG(LogTemp, Warning, TEXT("HeroData is null at index %d"), i);
            continue;
        }
        
        UUserWidget* BaseWidget = CreateWidget<UUserWidget>(this, HeroCardWidgetClass);
        UHeroCardWidget* HeroCard = Cast<UHeroCardWidget>(BaseWidget);

        if (!HeroCard)
        {
            UE_LOG(LogTemp, Error, TEXT("Failed to create HeroCard widget"));
            continue;
        }
        
        UE_LOG(LogTemp, Log, TEXT("Created hero card for index %d"), i);
        
        HeroCard->SetHeroData(HeroData);
        HeroCard->OnHeroSelected.AddDynamic(this, &UHeroSelectWidget::OnHeroSelected);
        
        int32 Row = i / ColumnCount;
        int32 Column = i % ColumnCount;
        
        UUniformGridSlot* GridSlot = HeroGrid->AddChildToUniformGrid(HeroCard);
        if (GridSlot)
        {
            GridSlot->SetRow(Row);
            GridSlot->SetColumn(Column);
            GridSlot->SetHorizontalAlignment(EHorizontalAlignment::HAlign_Center);
            GridSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
        }
    }
}

void UHeroSelectWidget::OnHeroSelected(UHeroData* Hero)
{
    SelectedHero = Hero;
    
    UCardGameInstance* GameInstance = GetCardGameInstance();
    if (GameInstance && Hero)
    {
        GameInstance->SelectHero(Hero);
        UE_LOG(LogTemp, Log, TEXT("Hero selected in widget: %s"), *Hero->HeroName.ToString());
    }
}

void UHeroSelectWidget::StartGameWithSelectedHero()
{
    UE_LOG(LogTemp, Error, TEXT("🎮 STARTGAMEWITHSSELECTEDHERO CALLED!"));
    
    if (!SelectedHero)
    {
        UE_LOG(LogTemp, Warning, TEXT("❌ No hero selected!"));
        return;
    }
    
    UCardGameInstance* GameInstance = GetCardGameInstance();
    if (GameInstance)
    {
        GameInstance->SelectHero(SelectedHero);
        
        FString LevelName = TEXT("GameplayLevel");  // ← ПРОВЕРЬ ИМЯ!
        UE_LOG(LogTemp, Error, TEXT("🔄 Opening level: %s"), *LevelName);
        
        UGameplayStatics::OpenLevel(GetWorld(), *LevelName);
        UE_LOG(LogTemp, Error, TEXT("✅ OpenLevel CALLED for %s"), *SelectedHero->HeroName.ToString());
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("❌ GameInstance NULL!"));
    }
}

void UHeroSelectWidget::ReturnToMainMenu()
{
    UGameplayStatics::OpenLevel(GetWorld(), TEXT("MainMenu"));
}

UCardGameInstance* UHeroSelectWidget::GetCardGameInstance() const
{
    return GetGameInstance<UCardGameInstance>();
}