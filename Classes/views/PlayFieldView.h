#pragma once

#include "cocos2d.h"
#include "views/CardView.h"
#include "models/CardModel.h"

/** 主牌区尺寸常量 */
const float kPlayfieldWidth = 1080.0f;
const float kPlayfieldHeight = 1500.0f;

/**
 * PlayFieldView — 主牌区视图
 * 管理主牌区中所有 CardView，负责布局和触摸事件分发。
 * 检测点击位置，找到最上层的翻开牌并触发回调。
 * 只持有 const model 列表指针，不修改模型。
 */
class PlayFieldView : public cocos2d::Node
{
public:
    /** 创建 PlayFieldView */
    static PlayFieldView* create();

    /** 初始化 */
    virtual bool init() override;

    /**
     * 添加一张卡牌到主牌区
     * @param cardView 卡牌视图指针
     */
    void addCard(CardView* cardView);

    /**
     * 从主牌区移除指定卡牌
     * @param cardId 要移除的卡牌id
     * @return 被移除的 CardView，未找到返回 nullptr
     */
    CardView* removeCard(int cardId);

    /**
     * 获取指定位置的卡牌视图
     * @param point 屏幕坐标
     * @return 命中的最上层翻开牌，未命中返回 nullptr
     */
    CardView* getCardAt(const cocos2d::Vec2& point);

    /**
     * 根据 cardId 查找卡牌视图
     * @param cardId 卡牌id
     * @return 找到的 CardView，未找到返回 nullptr
     */
    CardView* getCardViewById(int cardId);

    /**
     * 注册卡牌点击回调
     * @param callback 当卡牌被点击时触发，参数为 cardId
     */
    void setCardClickCallback(const std::function<void(int cardId)>& callback);

private:
    /** 初始化触摸事件 */
    void _setupTouchListener();

    std::function<void(int cardId)> _onCardClickCallback;      // 卡牌点击回调
    cocos2d::EventListenerTouchOneByOne* _touchListener;        // 触摸监听器
};
