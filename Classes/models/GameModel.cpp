#include "GameModel.h"

GameModel::GameModel()
{
}

CardModel* GameModel::getTrayTopCard()
{
    if (trayCards.empty())
    {
        return nullptr;
    }
    return &trayCards.back();
}

const CardModel* GameModel::getTrayTopCard() const
{
    if (trayCards.empty())
    {
        return nullptr;
    }
    return &trayCards.back();
}

CardModel* GameModel::getPlayfieldCardById(int id)
{
    for (auto& card : playfieldCards)
    {
        if (card.cardId == id)
        {
            return &card;
        }
    }
    return nullptr;
}

CardModel* GameModel::getTrayCardById(int id)
{
    for (auto& card : trayCards)
    {
        if (card.cardId == id)
        {
            return &card;
        }
    }
    return nullptr;
}

CardModel* GameModel::getStackCardById(int id)
{
    for (auto& card : stackCards)
    {
        if (card.cardId == id)
        {
            return &card;
        }
    }
    return nullptr;
}

CardModel* GameModel::getCardById(int id)
{
    CardModel* card = getPlayfieldCardById(id);
    if (card) return card;

    card = getTrayCardById(id);
    if (card) return card;

    return getStackCardById(id);
}

cocos2d::ValueMap GameModel::toValueMap() const
{
    cocos2d::ValueMap map;

    cocos2d::ValueVector playfieldVec;
    for (const auto& card : playfieldCards)
    {
        playfieldVec.push_back(cocos2d::Value(card.toValueMap()));
    }
    map["playfieldCards"] = playfieldVec;

    cocos2d::ValueVector trayVec;
    for (const auto& card : trayCards)
    {
        trayVec.push_back(cocos2d::Value(card.toValueMap()));
    }
    map["trayCards"] = trayVec;

    cocos2d::ValueVector stackVec;
    for (const auto& card : stackCards)
    {
        stackVec.push_back(cocos2d::Value(card.toValueMap()));
    }
    map["stackCards"] = stackVec;

    cocos2d::ValueVector undoVec;
    for (const auto& record : undoRecords)
    {
        undoVec.push_back(cocos2d::Value(record.toValueMap()));
    }
    map["undoRecords"] = undoVec;

    return map;
}

GameModel GameModel::fromValueMap(const cocos2d::ValueMap& map)
{
    GameModel model;

    const auto& playfieldVec = map.at("playfieldCards").asValueVector();
    for (const auto& item : playfieldVec)
    {
        model.playfieldCards.push_back(CardModel::fromValueMap(item.asValueMap()));
    }

    const auto& trayVec = map.at("trayCards").asValueVector();
    for (const auto& item : trayVec)
    {
        model.trayCards.push_back(CardModel::fromValueMap(item.asValueMap()));
    }

    const auto& stackVec = map.at("stackCards").asValueVector();
    for (const auto& item : stackVec)
    {
        model.stackCards.push_back(CardModel::fromValueMap(item.asValueMap()));
    }

    const auto& undoVec = map.at("undoRecords").asValueVector();
    for (const auto& item : undoVec)
    {
        model.undoRecords.push_back(UndoModel::fromValueMap(item.asValueMap()));
    }

    return model;
}
