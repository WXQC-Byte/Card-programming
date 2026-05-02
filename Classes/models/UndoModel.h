#pragma once

#include "cocos2d.h"

/** 区域标识常量 */
enum UndoZone
{
    UZ_PLAYFIELD = 0,       // 主牌区
    UZ_TRAY = 1,            // 底牌区
    UZ_STACK = 2            // 备用牌堆
};

/**
 * UndoModel — 单条回退记录数据模型
 * 记录一次卡牌移动操作的完整信息，用于回退时恢复状态。
 * 支持通过 cocos2d::ValueMap 进行序列化/反序列化。
 */
class UndoModel
{
public:
    UndoModel();

    /** 序列化为 ValueMap */
    cocos2d::ValueMap toValueMap() const;

    /** 从 ValueMap 反序列化 */
    static UndoModel fromValueMap(const cocos2d::ValueMap& map);

    /** 被移动的卡牌id */
    int cardId;

    /** 移动前的位置 */
    cocos2d::Vec2 fromPosition;

    /** 移动后的位置 */
    cocos2d::Vec2 toPosition;

    /** 来源区域（UndoZone） */
    int fromZone;

    /** 目标区域（UndoZone） */
    int toZone;

    /** 被替换的卡牌id（底牌区被替换的顶部牌，-1 表示无替换） */
    int replacedCardId;

    /** 操作描述（可选，便于调试） */
    std::string description;

    /** 被移动卡牌的花色（用于回退恢复） */
    int suit;

    /** 被移动卡牌的点数（用于回退恢复） */
    int face;

    /** 被替换卡牌的花色（-1 表示无替换） */
    int replacedCardSuit;

    /** 被替换卡牌的点数（-1 表示无替换） */
    int replacedCardFace;
};
