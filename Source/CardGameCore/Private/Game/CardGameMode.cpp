// Source/CardGameCore/Private/Game/CardGameMode.cpp
#include "Game/CardGameMode.h"
#include "Game/CardGameInstance.h"
#include "Game/CardGameState.h"
#include "Game/CardPlayerController.h"
#include "UI/GameUIWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Algo/RandomShuffle.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/SpectatorPawn.h"  // ✅ ДОБАВЛЕНО

ACardGameMode::ACardGameMode()
{
    PlayerControllerClass = ACardPlayerController::StaticClass();
    GameStateClass = ACardGameState::StaticClass();
    
    // ✅ ИСПРАВЛЕНО: Камера для card game
    static ConstructorHelpers::FClassFinder<APawn> CameraPawnClass(TEXT("/Engine/EngineSkybox/EngineSkybox"));
    if (CameraPawnClass.Class != nullptr)
    {
        DefaultPawnClass = CameraPawnClass.Class;
        UE_LOG(LogTemp, Warning, TEXT("✅ CameraPawnClass loaded: %s"), *CameraPawnClass.Class->GetName());
    }
    else
    {
        // ✅ ИСПРАВЛЕНО: Правильный fallback для UI/card games
        DefaultPawnClass = ASpectatorPawn::StaticClass();
        UE_LOG(LogTemp, Warning, TEXT("⚠️ Using SpectatorPawn fallback"));
    }
    
    UE_LOG(LogTemp, Warning, TEXT("🔥 CardGameMode CONSTRUCTOR CALLED!"));
}

// Остальные методы BeginPlay, SpawnGameUI, OnEndTurnRequested остаются БЕЗ ИЗМЕНЕНИЙ
void ACardGameMode::BeginPlay()
{
    UE_LOG(LogTemp, Error, TEXT("🚀🚀🚀 CARDGAMEMODE::BEGINPLAY START 🚀🚀🚀"));
    Super::BeginPlay();
    
    UE_LOG(LogTemp, Error, TEXT("=== GAME BEGIN! ==="));

    UCardGameInstance* GI = Cast<UCardGameInstance>(GetGameInstance());
    UE_LOG(LogTemp, Warning, TEXT("GameInstance: %s"), GI ? TEXT("OK") : TEXT("NULL!"));

    if (!GI || !GI->SelectedHero)
    {
        UE_LOG(LogTemp, Error, TEXT("❌ NO SELECTED HERO! Cannot start game."));
        return;
    }

    UE_LOG(LogTemp, Warning, TEXT("SelectedHero: %s"), *GI->SelectedHero->HeroName.ToString());
    UE_LOG(LogTemp, Warning, TEXT("PlayerDeck size: %d"), GI->PlayerDeck.Num());

    ACardGameState* MyGameState = GetGameState<ACardGameState>();
    UE_LOG(LogTemp, Warning, TEXT("MyGameState: %s"), MyGameState ? TEXT("OK") : TEXT("NULL!"));

    if (MyGameState)
    {
        MyGameState->PlayerHero = GI->SelectedHero;
        MyGameState->PlayerHealth = GI->SelectedHero->MaxHealth;
        MyGameState->PlayerDeck = GI->PlayerDeck;
        
        UE_LOG(LogTemp, Warning, TEXT("Player setup: %s, HP=%d, Deck=%d"), 
            *MyGameState->PlayerHero->HeroName.ToString(), MyGameState->PlayerHealth, MyGameState->PlayerDeck.Num());
        
        Algo::RandomShuffle(MyGameState->PlayerDeck);
        UE_LOG(LogTemp, Warning, TEXT("Deck shuffled!"));
        
        if (GI->AvailableHeroes.Num() > 1)
        {
            int32 EnemyIndex = FMath::RandRange(0, GI->AvailableHeroes.Num() - 1);
            while (GI->AvailableHeroes[EnemyIndex] == GI->SelectedHero)
                EnemyIndex = FMath::RandRange(0, GI->AvailableHeroes.Num() - 1);
                
            MyGameState->EnemyHero = GI->AvailableHeroes[EnemyIndex];
            UE_LOG(LogTemp, Warning, TEXT("Enemy selected: %s"), *MyGameState->EnemyHero->HeroName.ToString());
        }
        
        for (int i = 0; i < 3; i++)
        {
            MyGameState->DrawCardToHand();
        }
        
        UE_LOG(LogTemp, Log, TEXT("Game ready! Player: %s vs Enemy: %s"), 
            *MyGameState->PlayerHero->HeroName.ToString(),
            MyGameState->EnemyHero ? *MyGameState->EnemyHero->HeroName.ToString() : TEXT("None"));
    }

    SpawnGameUI();
    UE_LOG(LogTemp, Error, TEXT("🚀🚀🚀 CARDGAMEMODE::BEGINPLAY END 🚀🚀🚀"));
}

void ACardGameMode::SpawnGameUI()
{
    UE_LOG(LogTemp, Error, TEXT("🎮 SPAWNGAMEUI START"));
    
    APlayerController* PC = GetWorld()->GetFirstPlayerController();
    UE_LOG(LogTemp, Warning, TEXT("PlayerController: %s"), PC ? TEXT("OK") : TEXT("NULL!"));
    
    if (!PC) return;

    FString WidgetPath = TEXT("/Game/UI/Gameplay/WBP_GameUI.WBP_GameUI_C");
    UE_LOG(LogTemp, Warning, TEXT("Loading Widget: %s"), *WidgetPath);
    
    TSubclassOf<UUserWidget> GameUIClass = LoadClass<UUserWidget>(nullptr, *WidgetPath);
    UE_LOG(LogTemp, Warning, TEXT("GameUIClass loaded: %s"), GameUIClass ? TEXT("OK") : TEXT("NULL!"));

    if (!GameUIClass)
    {
        UE_LOG(LogTemp, Error, TEXT("❌ WBP_GameUI NOT FOUND! Check path: %s"), *WidgetPath);
        return;
    }

    UGameUIWidget* GameUI = CreateWidget<UGameUIWidget>(PC, GameUIClass);
    UE_LOG(LogTemp, Warning, TEXT("GameUI created: %s"), GameUI ? TEXT("OK") : TEXT("NULL!"));

    if (GameUI)
    {
        GameUI->AddToViewport(99);
        UE_LOG(LogTemp, Warning, TEXT("✅ GameUI added to viewport!"));
        
        ACardGameState* MyGameState = GetGameState<ACardGameState>();
        if (MyGameState)
        {
            GameUI->BindToGameState(MyGameState);
            UE_LOG(LogTemp, Warning, TEXT("✅ GameUI bound to GameState!"));
        }
    }
    
    UE_LOG(LogTemp, Error, TEXT("🎮 SPAWNGAMEUI END"));
}

UFUNCTION()
void ACardGameMode::OnEndTurnRequested()
{
    UE_LOG(LogTemp, Warning, TEXT("🔄 END TURN REQUESTED!"));
    
    if (ACardGameState* MyGameState = GetGameState<ACardGameState>())
    {
        MyGameState->NextTurn();
    }
}
