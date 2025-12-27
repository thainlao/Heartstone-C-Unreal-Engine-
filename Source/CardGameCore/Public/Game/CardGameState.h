// Source/CardGameCore/Public/Game/CardGameState.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"  // ← ИСПРАВЛЕНО!
#include "Data/CardData.h"
#include "Data/HeroData.h"
#include "CardGameState.generated.h"

UENUM(BlueprintType)
enum class ETurnPhase : uint8
{
    PlayerTurn,
    EnemyTurn,
    EndTurn
};

UCLASS()
class CARDGAMECORE_API ACardGameState : public AGameStateBase
{
    GENERATED_BODY()

public:
    ACardGameState();

    // Игрок
    UPROPERTY(BlueprintReadOnly, Category = "Game|Player")
    UHeroData* PlayerHero;

    UPROPERTY(BlueprintReadOnly, Category = "Game|Player")
    int32 PlayerMana = 1;

    UPROPERTY(BlueprintReadOnly, Category = "Game|Player")
    int32 PlayerMaxMana = 1;

    UPROPERTY(BlueprintReadOnly, Category = "Game|Player")
    int32 PlayerHealth = 30;

    UPROPERTY(BlueprintReadOnly, Category = "Game|Player")
    TArray<UCardData*> PlayerHand;

    UPROPERTY(BlueprintReadOnly, Category = "Game|Player")
    TArray<UCardData*> PlayerDeck;

    UPROPERTY(BlueprintReadOnly, Category = "Game|Player")
    TArray<UCardData*> PlayerBoard; // карты на столе

    // Противник (пока простой)
    UPROPERTY(BlueprintReadOnly, Category = "Game|Enemy")
    UHeroData* EnemyHero;

    UPROPERTY(BlueprintReadOnly, Category = "Game|Enemy")
    int32 EnemyMana = 1;

    UPROPERTY(BlueprintReadOnly, Category = "Game|Enemy")
    int32 EnemyMaxMana = 1;

    UPROPERTY(BlueprintReadOnly, Category = "Game|Enemy")
    int32 EnemyHealth = 30;

    UPROPERTY(BlueprintReadOnly, Category = "Game|Enemy")
    TArray<UCardData*> EnemyBoard;

    // Текущий ход
    UPROPERTY(BlueprintReadOnly, Category = "Game|Turn")
    ETurnPhase CurrentTurnPhase = ETurnPhase::PlayerTurn;

    UPROPERTY(BlueprintReadOnly, Category = "Game|Turn")
    int32 CurrentTurn = 1;

    UFUNCTION(BlueprintCallable, Category = "Game|Turn")
    void NextTurn();

    UFUNCTION(BlueprintCallable, Category = "Game|Deck")
    void DrawCardToHand();

    UFUNCTION(BlueprintCallable, Category = "Game|Deck")
    bool CanDrawCard() const { return PlayerDeck.Num() > 0; }

    UFUNCTION(BlueprintCallable, Category = "Game|Hand")
    int32 GetHandSize() const { return PlayerHand.Num(); }

    UFUNCTION(BlueprintCallable, Category = "Game|Deck")
    int32 GetDeckSize() const { return PlayerDeck.Num(); }

    UFUNCTION(BlueprintCallable, Category = "Game|Board")
    int32 GetBoardSize() const { return PlayerBoard.Num(); }
};
