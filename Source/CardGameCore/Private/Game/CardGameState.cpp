// Source/CardGameCore/Private/Game/CardGameState.cpp
#include "Game/CardGameState.h"
#include "Data/HeroData.h"
#include "Data/CardData.h"

ACardGameState::ACardGameState()
{
    PrimaryActorTick.bCanEverTick = false;
}

void ACardGameState::NextTurn()
{
    CurrentTurn++;
    
    // Мана растёт каждый ход (макс 10)
    PlayerMaxMana = FMath::Min(10, PlayerMaxMana + 1);
    PlayerMana = PlayerMaxMana;
    
    EnemyMaxMana = FMath::Min(10, EnemyMaxMana + 1);
    EnemyMana = EnemyMaxMana;
    
    // Переключение хода
    CurrentTurnPhase = (CurrentTurnPhase == ETurnPhase::PlayerTurn) 
        ? ETurnPhase::EnemyTurn 
        : ETurnPhase::PlayerTurn;

    UE_LOG(LogTemp, Log, TEXT("=== TURN %d: %s (Mana: %d/%d) ==="),
        CurrentTurn,
        CurrentTurnPhase == ETurnPhase::PlayerTurn ? TEXT("PLAYER") : TEXT("ENEMY"),
        CurrentTurnPhase == ETurnPhase::PlayerTurn ? PlayerMana : EnemyMana,
        CurrentTurnPhase == ETurnPhase::PlayerTurn ? PlayerMaxMana : EnemyMaxMana);

    // Игрок тянет карту в начале своего хода
    if (CurrentTurnPhase == ETurnPhase::PlayerTurn)
    {
        DrawCardToHand();
    }
}

void ACardGameState::DrawCardToHand()
{
    if (PlayerDeck.Num() == 0)
    {
        UE_LOG(LogTemp, Warning, TEXT("No cards left in deck!"));
        return;
    }

    // Берём верхнюю карту из колоды
    UCardData* Card = PlayerDeck[0];
    PlayerDeck.RemoveAt(0);

    // Рука максимум 10 карт (как в Hearthstone)
    if (PlayerHand.Num() < 10)
    {
        PlayerHand.Add(Card);
        UE_LOG(LogTemp, Log, TEXT("Drew: %s"), *Card->CardName.ToString());
    }
    else
    {
        // Перегрев — карта сгорает (пока логируем)
        UE_LOG(LogTemp, Warning, TEXT("Hand full! %s burned"), *Card->CardName.ToString());
    }
}
