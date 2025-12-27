// Source/CardGameCore/Public/UI/HearthstoneStyle.h
#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Components/SlateWrapperTypes.h"
#include "HearthstoneStyle.generated.h"

UCLASS(BlueprintType)  // ← УБРАЛ EditAnywhere!
class CARDGAMECORE_API UHearthstoneStyle : public UObject
{
    GENERATED_BODY()

public:
    UHearthstoneStyle();

    // Цвета Hearthstone
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Colors")
    FLinearColor PrimaryGold = FLinearColor(1.0f, 0.8f, 0.0f, 1.0f);  // Золотой

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Colors")
    FLinearColor DarkWood = FLinearColor(0.1f, 0.08f, 0.05f, 1.0f);    // Тёмное дерево

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Colors")
    FLinearColor ManaBlue = FLinearColor(0.2f, 0.6f, 1.0f, 1.0f);       // Голубой маны

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Colors")
    FLinearColor HealthRed = FLinearColor(1.0f, 0.2f, 0.2f, 1.0f);       // Красный HP

    // Размеры Hearthstone
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sizes")
    FVector2D CardSize = FVector2D(160, 220);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sizes")
    FVector2D HandCardSize = FVector2D(140, 200);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sizes")
    float BoardCardSpacing = 20.0f;

    // Шрифты Hearthstone-style
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fonts")
    FSlateFontInfo CardNameFont;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fonts")
    FSlateFontInfo ManaFont;

    // Градиенты для фона
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Background")
    FLinearColor BoardGradientTop = FLinearColor(0.15f, 0.1f, 0.05f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Background")
    FLinearColor BoardGradientBottom = FLinearColor(0.05f, 0.03f, 0.01f, 1.0f);
};
