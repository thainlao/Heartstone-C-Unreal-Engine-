// Source/CardGameCore/Public/Game/CardGameInstance.h
#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Data/HeroData.h"
#include "CardGameInstance.generated.h"

UCLASS()
class CARDGAMECORE_API UCardGameInstance : public UGameInstance
{
    GENERATED_BODY()

public:
    UCardGameInstance();
    
    // Выбранный герой (храним сам Data Asset)
    UPROPERTY(BlueprintReadWrite, Category = "Game State")
    UHeroData* SelectedHero;
    
    // Все доступные герои (храним инстансы Data Assets)
    UPROPERTY(BlueprintReadOnly, Category = "Game Data")
    TArray<UHeroData*> AvailableHeroes;

    // Текущая колода игрока (копия StarterDeck выбранного героя)
    UPROPERTY(BlueprintReadOnly, Category = "Game State")
    TArray<UCardData*> PlayerDeck;
    
    virtual void Init() override;
    
    UFUNCTION(BlueprintCallable, Category = "Hero System")
    void LoadAvailableHeroes();
    
    UFUNCTION(BlueprintCallable, Category = "Hero System")
    void SelectHero(UHeroData* Hero);

    // Собрать PlayerDeck из выбранного героя
    UFUNCTION(BlueprintCallable, Category = "Deck")
    void BuildPlayerDeckFromHero(int32 MaxCards = 30);
    
    UFUNCTION(BlueprintPure, Category = "Hero System")
    UHeroData* GetSelectedHeroData() const { return SelectedHero; }
};