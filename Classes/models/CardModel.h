#pragma once

#include "cocos2d.h"

// ============================================================
// 花色类型枚举
// ============================================================
enum CardSuitType
{
    CST_NONE = -1,
    CST_CLUBS,              // 0 - 梅花 ♣
    CST_DIAMONDS,           // 1 - 方块 ♦
    CST_HEARTS,             // 2 - 红桃 ♥
    CST_SPADES,             // 3 - 黑桃 ♠
    CST_NUM_CARD_SUIT_TYPES
};

// ============================================================
// 点数类型枚举（Face = 牌面点数）
// ============================================================
enum CardFaceType
{
    CFT_NONE = -1,
    CFT_ACE,                // 0 - A（点数值为1）
    CFT_TWO,                // 1 - 2（点数值为2）
    CFT_THREE,              // 2 - 3（点数值为3）
    CFT_FOUR,               // 3 - 4
    CFT_FIVE,               // 4 - 5
    CFT_SIX,                // 5 - 6
    CFT_SEVEN,              // 6 - 7
    CFT_EIGHT,              // 7 - 8
    CFT_NINE,               // 8 - 9
    CFT_TEN,                // 9 - 10
    CFT_JACK,               // 10 - J（点数值为11）
    CFT_QUEEN,              // 11 - Q（点数值为12）
    CFT_KING,               // 12 - K（点数值为13）
    CFT_NUM_CARD_FACE_TYPES
};

/**
 * CardModel — 单张卡牌运行时数据模型
 * 存储卡牌的唯一标识、花色、点数、位置、状态等运行时数据。
 * 支持通过 cocos2d::ValueMap 进行序列化/反序列化。
 */
class CardModel
{
public:
    CardModel();

    /** 获取匹配用的点数值（1~13） */
    int getPointValue() const;

    /** 序列化为 ValueMap */
    cocos2d::ValueMap toValueMap() const;

    /** 从 ValueMap 反序列化 */
    static CardModel fromValueMap(const cocos2d::ValueMap& map);

    /** 卡牌唯一标识 */
    int cardId;

    /** 花色 */
    CardSuitType suit;

    /** 点数 */
    CardFaceType face;

    /** 当前位置 */
    cocos2d::Vec2 position;

    /** 是否面朝上（翻开） */
    bool isFaceUp;

    /** 是否在主牌区 */
    bool isInPlayfield;

    /** 是否在底牌区 */
    bool isInTray;

    /** 是否在备用牌堆 */
    bool isInStack;
};
