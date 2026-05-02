#include "MatchService.h"
#include <cstdlib>

bool MatchService::canMatch(const CardModel& cardA, const CardModel& cardB)
{
    int pointA = getPointValue(cardA.face);
    int pointB = getPointValue(cardB.face);
    return std::abs(pointA - pointB) == 1;
}

int MatchService::getPointValue(CardFaceType face)
{
    if (face < 0 || face >= CFT_NUM_CARD_FACE_TYPES)
    {
        return 0;
    }
    return static_cast<int>(face) + 1;
}
