// Source/CardGameCore/Public/UI/GameUIWidget.h
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Game/CardGameState.h"
#include "Data/CardData.h"
#include "UI/CardWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/HorizontalBox.h"
#include "Components/CanvasPanel.h"
#include "GameUIWidget.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCardPlayed, UCardData*, CardPlayed);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEndTurnRequested);

UCLASS()
class CARDGAMECORE_API UGameUIWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

    UFUNCTION(BlueprintCallable, Category = "Game UI")
    void BindToGameState(ACardGameState* InGameState);

protected:
    // BIND WIDGETS
    UPROPERTY(meta = (BindWidget)) UCanvasPanel* MainCanvas;
    UPROPERTY(meta = (BindWidget)) UTextBlock* PlayerHealthText;
    UPROPERTY(meta = (BindWidget)) UTextBlock* PlayerManaText;
    UPROPERTY(meta = (BindWidget)) UTextBlock* PlayerDeckCountText;
    UPROPERTY(meta = (BindWidget)) UTextBlock* PlayerHandCountText;
    UPROPERTY(meta = (BindWidget)) UTextBlock* EnemyHealthText;
    UPROPERTY(meta = (BindWidget)) UTextBlock* EnemyManaText;
    UPROPERTY(meta = (BindWidget)) UTextBlock* EnemyDeckCountText;
    UPROPERTY(meta = (BindWidget)) UHorizontalBox* PlayerBoardBox;
    UPROPERTY(meta = (BindWidget)) UHorizontalBox* PlayerHandBox;
    UPROPERTY(meta = (BindWidget)) UButton* EndTurnButton;

    UPROPERTY()
    ACardGameState* GameState;

    UPROPERTY()
    TArray<UCardWidget*> ActiveCardWidgets;

private:
    void UpdateUI();
    void UpdateHandCards();
    void CreateCardWidget(UCardData* CardData, UHorizontalBox* ParentBox);
    UFUNCTION() void OnEndTurnClicked();
};
