// Source/CardGameCore/Public/UI/CardWidget.h
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Data/CardData.h"
#include "CardWidget.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCardPlayedSignature, UCardData*, CardData);

UCLASS()
class CARDGAMECORE_API UCardWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "Card")
    void SetCardData(UCardData* InCardData);

    UFUNCTION(BlueprintCallable, Category = "Card")
    FText GetDescription() const;

    UPROPERTY(BlueprintAssignable, Category = "Card")
    FOnCardPlayedSignature OnCardPlayed;

protected:
    // ✅ void вместо FReply!
    virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
    virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;

    UPROPERTY(meta = (BindWidget)) class UImage* CardImage;
    UPROPERTY(meta = (BindWidget)) class UTextBlock* CardNameText;
    UPROPERTY(meta = (BindWidget)) class UTextBlock* ManaCostText;
    UPROPERTY(meta = (BindWidget)) class UTextBlock* AttackText;
    UPROPERTY(meta = (BindWidget)) class UTextBlock* HealthText;
    UPROPERTY(meta = (BindWidget)) class UTextBlock* DescriptionText;

    UPROPERTY()
    UCardData* CardData;
};
