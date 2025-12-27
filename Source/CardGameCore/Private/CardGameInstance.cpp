// Source/CardGameCore/Private/Game/CardGameInstance.cpp
#include "Game/CardGameInstance.h"
#include "Engine/AssetManager.h"
#include "Engine/StreamableManager.h"
#include "Data/HeroData.h"
#include "Data/CardData.h"
#include "Misc/Paths.h"

UCardGameInstance::UCardGameInstance() : SelectedHero(nullptr) {}

void UCardGameInstance::Init()
{
    UE_LOG(LogTemp, Warning, TEXT("=== CardGameInstance::Init() ==="));
    Super::Init();
    LoadAvailableHeroes();
}

void UCardGameInstance::LoadAvailableHeroes()
{
    UE_LOG(LogTemp, Warning, TEXT("=== LOADING REAL HERO DATA ASSETS ==="));
    
    AvailableHeroes.Empty();
    
    // FSoftObjectPath для правильной загрузки
    TArray<FSoftObjectPath> HeroPaths = {
        FSoftObjectPath(TEXT("/Game/Data/Heroes/DA_Hero_Druid.DA_Hero_Druid")),
        FSoftObjectPath(TEXT("/Game/Data/Heroes/DA_Hero_Mage.DA_Hero_Mage")),
        FSoftObjectPath(TEXT("/Game/Data/Heroes/DA_Hero_Warrior.DA_Hero_Warrior")),
        FSoftObjectPath(TEXT("/Game/Data/Heroes/DA_Hero_Hunter.DA_Hero_Hunter")),
    };
    
    int32 LoadedCount = 0;
    
    for (const FSoftObjectPath& Path : HeroPaths)
    {
        UE_LOG(LogTemp, Log, TEXT("Trying to load: %s"), *Path.ToString());
        
        // Прямая загрузка UHeroData
        UHeroData* HeroData = Cast<UHeroData>(StaticLoadObject(UHeroData::StaticClass(), nullptr, *Path.ToString()));
        
        if (HeroData)
        {
            UE_LOG(LogTemp, Warning, TEXT("✅ UHeroData loaded successfully!"));
            UE_LOG(LogTemp, Warning, TEXT("   Name: '%s'"), *HeroData->HeroName.ToString());
            UE_LOG(LogTemp, Warning, TEXT("   Health: %d"), HeroData->MaxHealth);
            UE_LOG(LogTemp, Warning, TEXT("   Portrait: %s"), 
                HeroData->Portrait ? *HeroData->Portrait->GetName() : TEXT("NULL"));
            
            // Логируем размер колоды героя
            UE_LOG(LogTemp, Log, TEXT("   StarterDeck size: %d"), HeroData->StarterDeck.Num());
            
            AvailableHeroes.Add(HeroData);
            LoadedCount++;
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("❌ Failed to load HeroData from path: %s"), *Path.ToString());
            
            // Пробуем альтернативный способ
            UObject* LoadedObject = StaticLoadObject(UObject::StaticClass(), nullptr, *Path.ToString());
            if (LoadedObject)
            {
                UE_LOG(LogTemp, Warning, TEXT("   Object loaded as: %s"), *LoadedObject->GetClass()->GetName());
                
                HeroData = Cast<UHeroData>(LoadedObject);
                if (HeroData)
                {
                    UE_LOG(LogTemp, Warning, TEXT("   ✅ Successfully cast to UHeroData!"));
                    AvailableHeroes.Add(HeroData);
                    LoadedCount++;
                }
            }
        }
    }
    
    UE_LOG(LogTemp, Warning, TEXT("=== FINAL RESULT: Loaded %d/%d heroes ==="), LoadedCount, HeroPaths.Num());
    
    if (LoadedCount == 0)
    {
        UE_LOG(LogTemp, Error, TEXT("❌❌❌ CRITICAL: No heroes loaded!"));
        for (const FSoftObjectPath& Path : HeroPaths)
        {
            UE_LOG(LogTemp, Error, TEXT("   - %s"), *Path.ToString());
        }
    }
    else
    {
        for (int32 i = 0; i < AvailableHeroes.Num(); i++)
        {
            if (UHeroData* Hero = AvailableHeroes[i])
            {
                UE_LOG(LogTemp, Warning, TEXT("Loaded hero[%d]: %s (HP: %d, Deck: %d)"), 
                    i, *Hero->HeroName.ToString(), Hero->MaxHealth, Hero->StarterDeck.Num());
            }
        }
    }
}

void UCardGameInstance::SelectHero(UHeroData* Hero)
{
    SelectedHero = Hero;
    
    if (SelectedHero)
    {
        UE_LOG(LogTemp, Log, TEXT("Hero selected: %s"), *SelectedHero->HeroName.ToString());
        
        // Строим колоду автоматически при выборе героя
        BuildPlayerDeckFromHero();
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("SelectHero: null hero passed"));
    }
}

void UCardGameInstance::BuildPlayerDeckFromHero(int32 MaxCards)
{
    PlayerDeck.Empty();

    if (!SelectedHero)
    {
        UE_LOG(LogTemp, Warning, TEXT("BuildPlayerDeckFromHero: SelectedHero is null"));
        return;
    }

    const TArray<UCardData*>& SourceDeck = SelectedHero->StarterDeck;
    
    if (SourceDeck.Num() == 0)
    {
        UE_LOG(LogTemp, Warning, TEXT("BuildPlayerDeckFromHero: StarterDeck is empty for hero %s"),
            *SelectedHero->HeroName.ToString());
        return;
    }

    // Берём максимум MaxCards (по умолчанию 30)
    const int32 CardsToCopy = FMath::Min(SourceDeck.Num(), MaxCards > 0 ? MaxCards : 30);

    PlayerDeck.Reserve(CardsToCopy);
    
    int32 ValidCards = 0;
    for (int32 i = 0; i < CardsToCopy; ++i)
    {
        if (UCardData* Card = SourceDeck[i])
        {
            PlayerDeck.Add(Card);
            ValidCards++;
            
            // Логируем первую и последнюю карту для отладки
            if (i == 0 || i == CardsToCopy - 1)
            {
                UE_LOG(LogTemp, Log, TEXT("   Copied card[%d]: %s (Mana: %d)"), 
                    i, *Card->CardName.ToString(), Card->ManaCost);
            }
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("StarterDeck[%d] is null for hero %s"), i, *SelectedHero->HeroName.ToString());
        }
    }

    UE_LOG(LogTemp, Log, TEXT("✅ PlayerDeck built for %s: %d/%d cards copied (max: %d)"), 
        *SelectedHero->HeroName.ToString(), ValidCards, CardsToCopy, MaxCards);
}
