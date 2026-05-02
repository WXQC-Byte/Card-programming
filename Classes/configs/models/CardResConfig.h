#pragma once

#include <string>

/**
 * CardResConfig — 卡牌UI资源配置类
 * 根据卡牌花色(suit)和点数(face)返回对应的图片资源路径。
 * 所有方法均为静态方法，不持有状态。
 * 参数使用int类型，避免configs层依赖models层。
 */
class CardResConfig
{
public:
    /** 获取卡牌通用背景图路径（正面底图或背面图） */
    static std::string getCardGeneralPath();

    /**
     * 获取点数纹理路径
     * @param face 点数枚举值 (0=A, 1=2, ..., 12=K)
     * @param suit 花色枚举值 (0=梅花, 1=方块, 2=红桃, 3=黑桃)
     * @param isBig true=大号纹理(Playfield用), false=小号纹理(Tray用)
     */
    static std::string getNumberTexturePath(int face, int suit, bool isBig);

    /** 获取花色图标路径 */
    static std::string getSuitIconPath(int suit);

private:
    /** 将点数枚举值转为字符串表示 */
    static std::string _faceToString(int face);

    /** 判断花色是否为红色（方块、红桃） */
    static bool _isRedSuit(int suit);

    /** 根据花色返回颜色字符串 "black" 或 "red" */
    static std::string _suitToColorString(int suit);

    /** 资源根目录常量 */
    static const std::string kResRoot;
    static const std::string kNumberDir;
    static const std::string kSuitsDir;
};
