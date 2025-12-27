// Source/CardGameCore/Public/Game/CardGameMode.h
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Game/CardGameState.h"
#include "UI/GameUIWidget.h"  // ← ДОБАВИТЬ
#include "CardGameMode.generated.h"

UCLASS()
class CARDGAMECORE_API ACardGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ACardGameMode();

protected:
    virtual void BeginPlay() override;

    UFUNCTION()
    void SpawnGameUI();

    UFUNCTION()
    void OnEndTurnRequested();
};
