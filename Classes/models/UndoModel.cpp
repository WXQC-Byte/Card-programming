#include "UndoModel.h"

UndoModel::UndoModel()
    : cardId(-1)
    , fromPosition(cocos2d::Vec2::ZERO)
    , toPosition(cocos2d::Vec2::ZERO)
    , fromZone(UZ_PLAYFIELD)
    , toZone(UZ_PLAYFIELD)
    , replacedCardId(-1)
    , description("")
    , suit(-1)
    , face(-1)
    , replacedCardSuit(-1)
    , replacedCardFace(-1)
{
}

cocos2d::ValueMap UndoModel::toValueMap() const
{
    cocos2d::ValueMap map;
    map["cardId"] = cardId;
    map["fromPosX"] = fromPosition.x;
    map["fromPosY"] = fromPosition.y;
    map["toPosX"] = toPosition.x;
    map["toPosY"] = toPosition.y;
    map["fromZone"] = fromZone;
    map["toZone"] = toZone;
    map["replacedCardId"] = replacedCardId;
    map["description"] = description;
    map["suit"] = suit;
    map["face"] = face;
    map["replacedCardSuit"] = replacedCardSuit;
    map["replacedCardFace"] = replacedCardFace;
    return map;
}

UndoModel UndoModel::fromValueMap(const cocos2d::ValueMap& map)
{
    UndoModel model;
    model.cardId = map.at("cardId").asInt();
    model.fromPosition.x = map.at("fromPosX").asFloat();
    model.fromPosition.y = map.at("fromPosY").asFloat();
    model.toPosition.x = map.at("toPosX").asFloat();
    model.toPosition.y = map.at("toPosY").asFloat();
    model.fromZone = map.at("fromZone").asInt();
    model.toZone = map.at("toZone").asInt();
    model.replacedCardId = map.at("replacedCardId").asInt();
    model.description = map.at("description").asString();
    model.suit = map.at("suit").asInt();
    model.face = map.at("face").asInt();
    model.replacedCardSuit = map.at("replacedCardSuit").asInt();
    model.replacedCardFace = map.at("replacedCardFace").asInt();
    return model;
}
