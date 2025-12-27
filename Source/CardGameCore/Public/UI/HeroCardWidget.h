//Source/CardGameCore/Public/UI/HeroCardWidget.h
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Data/HeroData.h"
#include "HeroCardWidget.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHeroSelectedSignature, UHeroData*, SelectedHero);

UCLASS()
class CARDGAMECORE_API UHeroCardWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeConstruct() override;
    
    UFUNCTION(BlueprintCallable, Category = "Hero Card")
    void SetHeroData(UHeroData* InHeroData);
    
    UPROPERTY(BlueprintAssignable, Category = "Hero Card")
    FOnHeroSelectedSignature OnHeroSelected;

protected:
    UPROPERTY(meta = (BindWidget))
    class UImage* HeroPortrait;
    
    UPROPERTY(meta = (BindWidget))
    class UTextBlock* HeroNameText;
    
    UPROPERTY(meta = (BindWidget))
    class UTextBlock* HealthText;
    
    UPROPERTY(meta = (BindWidget))
    class UButton* SelectButton;
    
    UPROPERTY()
    UHeroData* HeroData;
    
private:
    UFUNCTION()
    void OnCardClicked();
    
    void CreateTestPortrait();
    UTexture2D* LoadDefaultPortrait();
};