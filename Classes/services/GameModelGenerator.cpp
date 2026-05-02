#include "GameModelGenerator.h"
#include <algorithm>
#include <random>
#include <chrono>

int GameModelGenerator::_nextCardId = 0;

int GameModelGenerator::_allocateId()
{
    return _nextCardId++;
}

void GameModelGenerator::resetIdCounter()
{
    _nextCardId = 0;
}

GameModel* GameModelGenerator::generate(const LevelConfig& config)
{
    GameModel* model = new GameModel();

    for (const auto& cfg : config.playfieldCards)
    {
        CardModel card;
        card.cardId = _allocateId();
        card.suit = static_cast<CardSuitType>(cfg.cardSuit);
        card.face = static_cast<CardFaceType>(cfg.cardFace);
        card.position = cocos2d::Vec2(cfg.posX, cfg.posY);
        card.isFaceUp = true;
        card.isInPlayfield = true;
        card.isInTray = false;
        card.isInStack = false;

        model->playfieldCards.push_back(card);
    }

    for (const auto& cfg : config.stackCards)
    {
        CardModel card;
        card.cardId = _allocateId();
        card.suit = static_cast<CardSuitType>(cfg.cardSuit);
        card.face = static_cast<CardFaceType>(cfg.cardFace);
        card.position = cocos2d::Vec2(cfg.posX, cfg.posY);
        card.isFaceUp = false;
        card.isInPlayfield = false;
        card.isInTray = false;
        card.isInStack = true;

        model->stackCards.push_back(card);
    }

    if (!model->stackCards.empty())
    {
        CardModel trayCard = model->stackCards.back();
        model->stackCards.pop_back();

        trayCard.isFaceUp = true;
        trayCard.isInTray = true;
        trayCard.isInStack = false;

        model->trayCards.push_back(trayCard);
    }

    return model;
}

GameModel* GameModelGenerator::generateRandom(int playfieldCount, int stackCount)
{
    // Build a full deck of 52 cards
    struct CardDef { int face; int suit; };
    std::vector<CardDef> deck;
    for (int face = 0; face < 13; ++face)
    {
        for (int suit = 0; suit < 4; ++suit)
        {
            deck.push_back({face, suit});
        }
    }

    // Shuffle with time-based seed
    unsigned seed = static_cast<unsigned>(
        std::chrono::system_clock::now().time_since_epoch().count());
    std::shuffle(deck.begin(), deck.end(), std::default_random_engine(seed));

    GameModel* model = new GameModel();

    int totalNeeded = playfieldCount + stackCount; // one stack card becomes initial tray
    if (totalNeeded > 52) totalNeeded = 52;
    if (playfieldCount > totalNeeded) playfieldCount = totalNeeded;

    // Generate playfield positions (5 columns x 3 rows for 15 cards)
    const float kMarginX = 120.0f;
    const float kMarginY = 150.0f;
    const float kColSpacing = (1080.0f - 2 * kMarginX) / 4.0f;  // 5 columns
    const float kRowSpacing = (1500.0f - 2 * kMarginY) / 2.0f;  // 3 rows

    int cardIndex = 0;

    // Create playfield cards
    for (int i = 0; i < playfieldCount && cardIndex < totalNeeded; ++i, ++cardIndex)
    {
        CardModel card;
        card.cardId = _allocateId();
        card.face = static_cast<CardFaceType>(deck[cardIndex].face);
        card.suit = static_cast<CardSuitType>(deck[cardIndex].suit);

        int col = i % 5;
        int row = i / 5;
        float posX = kMarginX + col * kColSpacing;
        float posY = 1500.0f - kMarginY - row * kRowSpacing;
        // Add small random offset for natural look
        posX += static_cast<float>(rand() % 30 - 15);
        posY += static_cast<float>(rand() % 20 - 10);
        card.position = cocos2d::Vec2(posX, posY);

        card.isFaceUp = true;
        card.isInPlayfield = true;
        card.isInTray = false;
        card.isInStack = false;

        model->playfieldCards.push_back(card);
    }

    // Create stack cards
    for (int i = 0; i < stackCount && cardIndex < totalNeeded; ++i, ++cardIndex)
    {
        CardModel card;
        card.cardId = _allocateId();
        card.face = static_cast<CardFaceType>(deck[cardIndex].face);
        card.suit = static_cast<CardSuitType>(deck[cardIndex].suit);
        card.position = cocos2d::Vec2(0, 0);
        card.isFaceUp = false;
        card.isInPlayfield = false;
        card.isInTray = false;
        card.isInStack = true;

        model->stackCards.push_back(card);
    }

    // Take the last stack card as initial tray card
    if (!model->stackCards.empty())
    {
        CardModel trayCard = model->stackCards.back();
        model->stackCards.pop_back();

        trayCard.isFaceUp = true;
        trayCard.isInTray = true;
        trayCard.isInStack = false;

        model->trayCards.push_back(trayCard);
    }

    return model;
}
