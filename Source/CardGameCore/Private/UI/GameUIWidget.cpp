// Source/CardGameCore/Private/UI/GameUIWidget.cpp
#include "UI/GameUIWidget.h"
#include "Game/CardGameState.h"
#include "UI/CardWidget.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Components/HorizontalBox.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/HorizontalBoxSlot.h"
#include "Engine/Engine.h"

void UGameUIWidget::NativeConstruct()
{
    Super::NativeConstruct();

    // ✅ ПРОГРАММНЫЙ BIND (BindWidget НЕ НУЖЕН)
    PlayerHandBox = Cast<UHorizontalBox>(GetWidgetFromName(TEXT("PlayerHandBox")));
    EndTurnButton = Cast<UButton>(GetWidgetFromName(TEXT("EndTurnButton")));
    PlayerHealthText = Cast<UTextBlock>(GetWidgetFromName(TEXT("PlayerHealthText")));
    PlayerManaText = Cast<UTextBlock>(GetWidgetFromName(TEXT("PlayerManaText")));
    PlayerDeckCountText = Cast<UTextBlock>(GetWidgetFromName(TEXT("PlayerDeckCountText")));
    PlayerHandCountText = Cast<UTextBlock>(GetWidgetFromName(TEXT("PlayerHandCountText")));
    EnemyHealthText = Cast<UTextBlock>(GetWidgetFromName(TEXT("EnemyHealthText")));
    EnemyManaText = Cast<UTextBlock>(GetWidgetFromName(TEXT("EnemyManaText")));
    EnemyDeckCountText = Cast<UTextBlock>(GetWidgetFromName(TEXT("EnemyDeckCountText")));

    UE_LOG(LogTemp, Warning, TEXT("🔍 AUTO-BIND: PlayerHandBox=%s"), 
        PlayerHandBox ? TEXT("OK") : TEXT("NULL"));

    if (EndTurnButton)
        EndTurnButton->OnClicked.AddDynamic(this, &UGameUIWidget::OnEndTurnClicked);

    UE_LOG(LogTemp, Log, TEXT("GameUIWidget constructed"));
}

void UGameUIWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    
    static float UpdateTimer = 0.0f;
    UpdateTimer += InDeltaTime;
    
    if (UpdateTimer > 0.1f && GameState)  // 10 FPS для UI
    {
        UpdateUI();  // ✅ ТОЛЬКО ТЕКСТЫ (HP, Mana, Counts)
        UpdateTimer = 0.0f;
    }
}

void UGameUIWidget::BindToGameState(ACardGameState* InGameState)
{
    GameState = InGameState;
    UE_LOG(LogTemp, Log, TEXT("GameUIWidget bound to GameState"));
    
    // ✅ ЗАПУСК КАРТ ПРИ ПЕРВОМ BIND (3 карты уже нарисованы)
    if (GameState && GameState->PlayerHand.Num() > 0)
    {
        FTimerHandle TimerHandle;
        GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &UGameUIWidget::UpdateHandCards, 0.1f, false);
        UE_LOG(LogTemp, Warning, TEXT("⏰ HandCards update scheduled"));
    }
}

void UGameUIWidget::UpdateUI()
{
    if (!GameState) return;

    // ✅ ТОЛЬКО ТЕКСТЫ (HP, Mana, Counts) — БЕЗ КАРТ!
    if (PlayerHealthText)
        PlayerHealthText->SetText(FText::FromString(FString::Printf(TEXT("HP: %d"), GameState->PlayerHealth)));
    
    if (PlayerManaText)
        PlayerManaText->SetText(FText::FromString(FString::Printf(TEXT("Mana: %d/%d"), 
            GameState->PlayerMana, GameState->PlayerMaxMana)));
    
    if (PlayerDeckCountText)
        PlayerDeckCountText->SetText(FText::FromString(FString::Printf(TEXT("Deck: %d"), GameState->GetDeckSize())));
    
    if (PlayerHandCountText)
        PlayerHandCountText->SetText(FText::FromString(FString::Printf(TEXT("Hand: %d/10"), GameState->GetHandSize())));

    // Противник
    if (EnemyHealthText)
        EnemyHealthText->SetText(FText::FromString(FString::Printf(TEXT("HP: %d"), GameState->EnemyHealth)));
    
    if (EnemyManaText)
        EnemyManaText->SetText(FText::FromString(FString::Printf(TEXT("Mana: %d/%d"), 
            GameState->EnemyMana, GameState->EnemyMaxMana)));
    
    if (EnemyDeckCountText)
        EnemyDeckCountText->SetText(FText::FromString(FString::Printf(TEXT("Deck: %d"), GameState->EnemyBoard.Num())));

    if (EndTurnButton)
        EndTurnButton->SetIsEnabled(GameState->CurrentTurnPhase == ETurnPhase::PlayerTurn);
}

void UGameUIWidget::UpdateHandCards()
{
    if (!GameState || !PlayerHandBox) 
    {
        if (!PlayerHandBox)
        {
            PlayerHandBox = Cast<UHorizontalBox>(GetWidgetFromName(TEXT("PlayerHandBox")));
        }
        return;
    }
    
    // ✅ ПРОВЕРКА ИЗМЕНЕНИЙ (ТОЛЬКО ПРИ ИЗМЕНЕНИИ РУКИ)
    static int32 LastHandSize = 0;
    static TArray<UCardData*> LastHand;
    
    int32 CurrentHandSize = GameState->PlayerHand.Num();
    if (CurrentHandSize == LastHandSize && CurrentHandSize == LastHand.Num())
    {
        bool bHandUnchanged = true;
        for (int32 i = 0; i < CurrentHandSize; i++)
        {
            if (GameState->PlayerHand[i] != LastHand[i])
            {
                bHandUnchanged = false;
                break;
            }
        }
        if (bHandUnchanged) return;  // Карты не изменились
    }
    
    LastHandSize = CurrentHandSize;
    LastHand = GameState->PlayerHand;

    UE_LOG(LogTemp, Warning, TEXT("🔄 UpdateHandCards: %d cards (CHANGED)"), CurrentHandSize);

    // Очищаем старые виджеты
    for (UCardWidget* CardWidget : ActiveCardWidgets)
        if (CardWidget && CardWidget->IsValidLowLevel()) 
            CardWidget->RemoveFromParent();
    ActiveCardWidgets.Empty();

    // Создаём новые с 60px spacing
    for (int32 i = 0; i < GameState->PlayerHand.Num(); i++)
    {
        UCardData* CardData = GameState->PlayerHand[i];
        if (CardData)
        {
            CreateCardWidget(CardData, PlayerHandBox);
        }
    }
    
    UE_LOG(LogTemp, Warning, TEXT("✅ PlayerHandBox CHILDREN=%d"), PlayerHandBox->GetChildrenCount());
}

void UGameUIWidget::CreateCardWidget(UCardData* CardData, UHorizontalBox* ParentBox)
{
    if (!CardData || !ParentBox) return;

    // ✅ WBP_CardWidget (ваш путь)
    FString WidgetPath = TEXT("/Game/UI/Gameplay/WBP_CardWidget.WBP_CardWidget_C");
    TSubclassOf<UUserWidget> CardWidgetClass = LoadClass<UUserWidget>(nullptr, *WidgetPath);
    
    if (!CardWidgetClass) return;

    UCardWidget* CardWidget = CreateWidget<UCardWidget>(this, CardWidgetClass);
    if (!CardWidget) return;

    CardWidget->SetCardData(CardData);
    
    ParentBox->AddChild(CardWidget);
    if (UHorizontalBoxSlot* HBoxSlot = Cast<UHorizontalBoxSlot>(CardWidget->Slot))
    {
        // ✅ 60px ПРОСТРАНСТВО МЕЖДУ КАРТАМИ (Hearthstone-style)
        HBoxSlot->SetPadding(FMargin(30.0f, 0.0f, 30.0f, 0.0f));
        HBoxSlot->SetHorizontalAlignment(EHorizontalAlignment::HAlign_Center);
        HBoxSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Bottom);
    }
    
    ActiveCardWidgets.Add(CardWidget);
}

UFUNCTION()
void UGameUIWidget::OnEndTurnClicked()
{
    if (GameState && GameState->CurrentTurnPhase == ETurnPhase::PlayerTurn)
    {
        UE_LOG(LogTemp, Log, TEXT("End Turn clicked!"));
        // TODO: Вызвать GameMode->OnEndTurnRequested()
    }
}
