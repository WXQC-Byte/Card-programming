#pragma once

#include <vector>

/**
 * CardConfig — 单张卡牌的静态配置数据
 * 对应关卡JSON中 Playfield/Stack 数组的每个元素
 */
struct CardConfig
{
    /** 点数，对应 CardFaceType 枚举值：0=A, 1=2, ..., 12=K */
    int cardFace;

    /** 花色，对应 CardSuitType 枚举值：0=梅花, 1=方块, 2=红桃, 3=黑桃 */
    int cardSuit;

    /** X坐标 */
    float posX;

    /** Y坐标 */
    float posY;
};

/**
 * LevelConfig — 关卡配置数据类
 * 包含主牌区和备用牌堆中所有卡牌的静态配置
 */
struct LevelConfig
{
    /** 主牌区（Playfield）卡牌配置列表 */
    std::vector<CardConfig> playfieldCards;

    /** 备用牌堆（Stack）卡牌配置列表 */
    std::vector<CardConfig> stackCards;
};
