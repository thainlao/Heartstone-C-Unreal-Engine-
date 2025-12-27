// Source/CardGameCore/Public/UI/HeroSelectWidget.h
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Data/HeroData.h"
#include "Components/Button.h"          
#include "Components/UniformGridPanel.h"
#include "HeroSelectWidget.generated.h"

class UCardGameInstance;
class UUniformGridPanel;
class UHeroCardWidget;

UCLASS()
class CARDGAMECORE_API UHeroSelectWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    UHeroSelectWidget(const FObjectInitializer& ObjectInitializer);
    
    virtual void NativeConstruct() override;
    
    UFUNCTION(BlueprintCallable, Category = "Hero Selection")
    void PopulateHeroCards();
    
    UFUNCTION(BlueprintCallable, Category = "Hero Selection")
    void OnHeroSelected(UHeroData* Hero);
    
    UFUNCTION(BlueprintCallable, Category = "Hero Selection")
    void StartGameWithSelectedHero();
    
    UFUNCTION(BlueprintCallable, Category = "Hero Selection")
    void ReturnToMainMenu();

protected:
    UPROPERTY(meta = (BindWidget)) UButton* StartGameButton;  // ← КНОПКА START GAME!

    UPROPERTY(BlueprintReadOnly, Category = "Widgets", meta = (BindWidget))
    UUniformGridPanel* HeroGrid;
    
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Widgets")
    TSubclassOf<UUserWidget> HeroCardWidgetClass;
    
    UPROPERTY(BlueprintReadOnly, Category = "Selection")
    UHeroData* SelectedHero;
    
private:
    UCardGameInstance* GetCardGameInstance() const;
};