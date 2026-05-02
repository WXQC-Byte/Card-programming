#include "CardModel.h"

CardModel::CardModel()
    : cardId(-1)
    , suit(CST_NONE)
    , face(CFT_NONE)
    , position(cocos2d::Vec2::ZERO)
    , isFaceUp(false)
    , isInPlayfield(false)
    , isInTray(false)
    , isInStack(false)
{
}

int CardModel::getPointValue() const
{
    if (face < 0 || face >= CFT_NUM_CARD_FACE_TYPES)
    {
        return 0;
    }
    return static_cast<int>(face) + 1;
}

cocos2d::ValueMap CardModel::toValueMap() const
{
    cocos2d::ValueMap map;
    map["cardId"] = cardId;
    map["suit"] = static_cast<int>(suit);
    map["face"] = static_cast<int>(face);
    map["posX"] = position.x;
    map["posY"] = position.y;
    map["isFaceUp"] = isFaceUp;
    map["isInPlayfield"] = isInPlayfield;
    map["isInTray"] = isInTray;
    map["isInStack"] = isInStack;
    return map;
}

CardModel CardModel::fromValueMap(const cocos2d::ValueMap& map)
{
    CardModel model;
    model.cardId = map.at("cardId").asInt();
    model.suit = static_cast<CardSuitType>(map.at("suit").asInt());
    model.face = static_cast<CardFaceType>(map.at("face").asInt());
    model.position.x = map.at("posX").asFloat();
    model.position.y = map.at("posY").asFloat();
    model.isFaceUp = map.at("isFaceUp").asBool();
    model.isInPlayfield = map.at("isInPlayfield").asBool();
    model.isInTray = map.at("isInTray").asBool();
    model.isInStack = map.at("isInStack").asBool();
    return model;
}
