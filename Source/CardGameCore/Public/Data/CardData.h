// Source/CardGameCore/Public/Data/CardData.h
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CardData.generated.h"

UENUM(BlueprintType)
enum class ECardType : uint8
{
    Minion,
    Spell,
    Weapon,      // на будущее
    HeroPower    // на будущее
};

UENUM(BlueprintType)
enum class ECardTribe : uint8
{
    None,
    Dragon,
    Beast,
    Demon,
    // ...
};

UENUM(BlueprintType)
enum class ECardKeyword : uint8
{
    None,
    Charge,         // Рывок
    Taunt,          // Провокация
    Deathrattle,    // Предсмертный хрип
    Battlecry,      // Боевой клич
};

UCLASS(BlueprintType)
class CARDGAMECORE_API UCardData : public UDataAsset
{
    GENERATED_BODY()

public:
    // Тип карты: существо, заклинание и т.д.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Card")
    ECardType CardType = ECardType::Minion;

    // Общие данные
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Card")
    FText CardName;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Card")
    FText Description;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Card")
    UTexture2D* Artwork;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Card", meta=(ClampMin="0", ClampMax="20"))
    int32 ManaCost = 0;

    // Только для существ (для Spell можно просто оставить 0 / игнорировать)
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Card|Minion", meta=(ClampMin="0", ClampMax="20"))
    int32 Attack = 0;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Card|Minion", meta=(ClampMin="1", ClampMax="20"))
    int32 Health = 1;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Card|Minion")
    ECardTribe Tribe = ECardTribe::None;

    // Ключевые слова (рывок, боевой клич и т.д.)
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Card|Keywords")
    TArray<ECardKeyword> Keywords;

    // Идентификатор эффекта (боевой клич / заклинание / предсмертный хрип)
    // По нему в коде определяется конкретная логика
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Card|Effect")
    FName EffectID;

    // Опционально: дополнительное числовое значение эффекта (урон, количество маны и т.п.)
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Card|Effect")
    int32 EffectValue = 0;
};
