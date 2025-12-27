// Source/CardGameCore/Private/UI/HearthstoneStyle.cpp
#include "UI/HearthstoneStyle.h"
#include "Engine/Font.h"

UHearthstoneStyle::UHearthstoneStyle()
{
    // ✅ LoadObject в КОНСТРУКТОРЕ (НЕ глобально!)
    UFont* GameFont = LoadObject<UFont>(nullptr, TEXT("/Game/Data/Fonts/gameFont_Font.gameFont_Font"));
    
    if (GameFont)
    {
        // ✅ UE5.7: UFont + size ТОЛЬКО!
        CardNameFont = FSlateFontInfo(GameFont, 20);
        ManaFont = FSlateFontInfo(GameFont, 24);
        UE_LOG(LogTemp, Warning, TEXT("✅ GameFont LOADED: %s"), *GameFont->GetName());
    }
    else
    {
        // ✅ FString вместо FName!
        CardNameFont = FSlateFontInfo(TEXT("Roboto"), 20);
        ManaFont = FSlateFontInfo(TEXT("Roboto"), 24);
        UE_LOG(LogTemp, Warning, TEXT("⚠️ GameFont NOT FOUND → using default"));
    }
}
