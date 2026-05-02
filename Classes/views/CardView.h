#pragma once

#include "cocos2d.h"
#include "models/CardModel.h"

/** 卡牌移动动画时长（秒） */
const float kMoveAnimationDuration = 0.3f;

/**
 * CardView — 单张卡牌视图
 * 继承自 cocos2d::Sprite，绑定一张 CardModel 显示卡牌正面或背面。
 * 提供翻牌、平移、匹配动画接口。通过回调通知点击事件。
 * 只持有 const CardModel*，不修改模型数据。
 */
class CardView : public cocos2d::Sprite
{
public:
    /**
     * 创建 CardView
     * @param model 关联的 CardModel 指针（只读）
     */
    static CardView* create(const CardModel* model);

    /** 初始化 */
    virtual bool init() override;

    /** 更新关联的模型指针 */
    void setModel(const CardModel* model);

    /**
     * 更新纹理（根据 isFaceUp 切换正面/背面）
     */
    void updateTexture();

    /**
     * 翻牌动画：沿X轴缩放翻转，中间点切换纹理
     * @param callback 翻转完成后回调
     */
    void flip(const std::function<void()>& callback = nullptr);

    /**
     * 平移到目标位置
     * @param target 目标坐标
     * @param duration 动画时长，默认使用 kMoveAnimationDuration
     */
    void moveToPosition(const cocos2d::Vec2& target, float duration = kMoveAnimationDuration);

    /**
     * 匹配成功动画（本质是 MoveTo，语义化命名）
     * @param target 目标坐标（底牌区顶部）
     */
    void playMatchAnimation(const cocos2d::Vec2& target);

    /**
     * 注册点击回调
     * @param callback 当卡牌被点击时触发，参数为 cardId
     */
    void setClickCallback(const std::function<void(int cardId)>& callback);

    /** 获取关联的 cardId */
    int getCardId() const;

private:
    const CardModel* _model;                                // 关联的卡牌数据模型（只读）
    std::function<void(int cardId)> _onClickCallback;       // 点击回调
};
