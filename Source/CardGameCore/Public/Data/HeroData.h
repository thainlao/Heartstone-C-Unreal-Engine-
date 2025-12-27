// Source/CardGameCore/Public/Data/HeroData.h

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Engine/DataTable.h"
#include "HeroData.generated.h"

class UCardData;

// Структура для Data Table (альтернатива Data Asset)
USTRUCT(BlueprintType) struct FHeroDataTableRow : public FTableRowBase {
    GENERATED_BODY()
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FText HeroName;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FText Description;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    UTexture2D* Portrait;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "1", ClampMax = "50"))
    int32 MaxHealth = 30;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0", ClampMax = "10"))
    int32 StartingMana = 1;
    
    // Можно добавить ссылку на начальную колоду
    // UPROPERTY(EditAnywhere, BlueprintReadWrite)
    // TArray<TSubclassOf<class UCardData>> StarterDeck;
};

// Data Asset версия (более гибкая)
UCLASS(BlueprintType)
class CARDGAMECORE_API UHeroData : public UDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Hero")
    FText HeroName;
    
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Hero")
    FText Description;
    
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Hero")
    UTexture2D* Portrait;
    
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Hero", meta = (ClampMin = "1", ClampMax = "50"))
    int32 MaxHealth = 30;
    
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Hero", meta = (ClampMin = "0", ClampMax = "10"))
    int32 StartingMana = 1;
    
    // UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Hero")
    // TArray<TSubclassOf<class UCardData>> StarterDeck;
    
    // Специальная способность (можно расширить позже)
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Hero")
    FName HeroPowerID;

    // Стартовая колода героя (по умолчанию максимум 30, но не жёстко)
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Hero|Deck", meta=(ClampMin="0", ClampMax="60"))
    TArray<UCardData*> StarterDeck;
};