#include "CardResConfig.h"

const std::string CardResConfig::kResRoot = "res/";
const std::string CardResConfig::kNumberDir = "res/number/";
const std::string CardResConfig::kSuitsDir = "res/suits/";

std::string CardResConfig::getCardGeneralPath()
{
    return kResRoot + "card_general.png";
}

std::string CardResConfig::getNumberTexturePath(int face, int suit, bool isBig)
{
    std::string sizePrefix = isBig ? "big_" : "small_";
    std::string colorStr = _suitToColorString(suit);
    std::string faceStr = _faceToString(face);

    return kNumberDir + sizePrefix + colorStr + "_" + faceStr + ".png";
}

std::string CardResConfig::getSuitIconPath(int suit)
{
    std::string suitName;
    switch (suit)
    {
        case 0: suitName = "club"; break;
        case 1: suitName = "diamond"; break;
        case 2: suitName = "heart"; break;
        case 3: suitName = "spade"; break;
        default: suitName = "club"; break;
    }
    return kSuitsDir + suitName + ".png";
}

std::string CardResConfig::_faceToString(int face)
{
    switch (face)
    {
        case 0:  return "A";
        case 1:  return "2";
        case 2:  return "3";
        case 3:  return "4";
        case 4:  return "5";
        case 5:  return "6";
        case 6:  return "7";
        case 7:  return "8";
        case 8:  return "9";
        case 9:  return "10";
        case 10: return "J";
        case 11: return "Q";
        case 12: return "K";
        default: return "A";
    }
}

bool CardResConfig::_isRedSuit(int suit)
{
    return (suit == 1 || suit == 2);
}

std::string CardResConfig::_suitToColorString(int suit)
{
    return _isRedSuit(suit) ? "red" : "black";
}
