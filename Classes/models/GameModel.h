#pragma once

#include <list>
#include "CardModel.h"
#include "UndoModel.h"

/**
 * GameModel — 游戏运行时总数据模型
 * 持有所有区域的卡牌数据和回退记录列表。
 * 提供便捷的查询方法。支持通过 cocos2d::ValueMap 进行序列化/反序列化。
 */
class GameModel
{
public:
    GameModel();

    /**
     * 获取底牌区顶部牌指针（trayCards 最后一张）
     * @return 顶部牌指针，trayCards 为空时返回 nullptr
     */
    CardModel* getTrayTopCard();

    /** 获取底牌区顶部牌指针（只读版本） */
    const CardModel* getTrayTopCard() const;

    /**
     * 根据 cardId 在主牌区中查找卡牌
     * @param id 要查找的卡牌id
     * @return 找到的卡牌指针，未找到返回 nullptr
     */
    CardModel* getPlayfieldCardById(int id);

    /**
     * 根据 cardId 在底牌区中查找卡牌
     * @param id 要查找的卡牌id
     * @return 找到的卡牌指针，未找到返回 nullptr
     */
    CardModel* getTrayCardById(int id);

    /**
     * 根据 cardId 在备用牌堆中查找卡牌
     * @param id 要查找的卡牌id
     * @return 找到的卡牌指针，未找到返回 nullptr
     */
    CardModel* getStackCardById(int id);

    /** 根据 cardId 在所有区域中查找卡牌 */
    CardModel* getCardById(int id);

    /** 序列化为 ValueMap */
    cocos2d::ValueMap toValueMap() const;

    /** 从 ValueMap 反序列化 */
    static GameModel fromValueMap(const cocos2d::ValueMap& map);

    /** 主牌区卡牌列表 */
    std::list<CardModel> playfieldCards;

    /** 底牌区卡牌列表（最后一张为顶部牌） */
    std::list<CardModel> trayCards;

    /** 备用牌堆卡牌列表（最后一张为顶部牌） */
    std::list<CardModel> stackCards;

    /** 回退记录列表 */
    std::list<UndoModel> undoRecords;
};
