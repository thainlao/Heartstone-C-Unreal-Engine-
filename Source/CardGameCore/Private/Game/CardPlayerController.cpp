// Source/CardGameCore/Private/Game/CardPlayerController.cpp
#include "Game/CardPlayerController.h"
#include "Blueprint/UserWidget.h"

void ACardPlayerController::BeginPlay()
{
    Super::BeginPlay();

    // показываем курсор
    bShowMouseCursor = true;
    bEnableClickEvents = true;
    bEnableMouseOverEvents = true;

    // режим ввода: игра + UI (чтобы и кнопки, и клик по полю)
    FInputModeGameAndUI InputMode;
    InputMode.SetHideCursorDuringCapture(false);
    InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
    SetInputMode(InputMode);
}
