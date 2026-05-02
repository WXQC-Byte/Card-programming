#pragma once

#include "models/CardModel.h"

/**
 * MatchService — 匹配逻辑服务
 * 无状态，提供静态方法判断两张卡牌是否可匹配。
 * 匹配规则：点数差1，无花色限制。
 */
class MatchService
{
public:
    /**
     * 判断两张牌是否可匹配
     * @param cardA 第一张牌
     * @param cardB 第二张牌
     * @return 点数差1时返回 true
     */
    static bool canMatch(const CardModel& cardA, const CardModel& cardB);

    /**
     * 将 CardFaceType 枚举转为点数值
     * @param face 点数枚举
     * @return 1~13 的点数值
     */
    static int getPointValue(CardFaceType face);
};
