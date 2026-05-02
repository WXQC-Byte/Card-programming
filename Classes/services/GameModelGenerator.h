#pragma once

#include "configs/models/LevelConfig.h"
#include "models/GameModel.h"

class GameModelGenerator
{
public:
    static GameModel* generate(const LevelConfig& config);

    /**
     * Generate a random game model with no duplicate cards.
     * Cards are dealt from a shuffled 52-card deck.
     * @param playfieldCount Number of cards in playfield
     * @param stackCount Number of cards in stack (one becomes initial tray card)
     * @return Generated GameModel pointer (caller manages lifetime)
     */
    static GameModel* generateRandom(int playfieldCount, int stackCount);

    /** Reset the internal card id counter */
    static void resetIdCounter();

private:
    static int _nextCardId;
    static int _allocateId();
};
