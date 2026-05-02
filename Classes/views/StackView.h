#pragma once

#include "cocos2d.h"
#include "views/CardView.h"

/**
 * StackView — 备用牌堆视图
 * 显示叠放的备用牌堆和剩余张数，点击可抽取一张牌到底牌区。
 * 位于底部 1080×580 区域内，与 TrayView 并列。
 */
class StackView : public cocos2d::Node
{
public:
    /** 创建 StackView */
    static StackView* create();

    /** 初始化 */
    virtual bool init() override;

    /**
     * 更新剩余张数显示
     * @param remaining 剩余张数
     */
    void updateCount(int remaining);

    /**
     * 从牌堆弹出一张牌并移动到底牌区目标位置
     * @param card 弹出的卡牌视图
     * @param trayTarget 底牌区目标位置
     */
    void popCardToTray(CardView* card, const cocos2d::Vec2& trayTarget);

    /**
     * 注册抽牌点击回调
     * @param callback 点击牌堆时触发
     */
    void setDrawCallback(const std::function<void()>& callback);

private:
    /** 初始化触摸事件 */
    void _setupTouchListener();

    cocos2d::Label* _countLabel;                              // 剩余张数标签
    cocos2d::Sprite* _stackIcon;                               // 牌堆图标
    std::function<void()> _onDrawCallback;                     // 抽牌回调
    cocos2d::EventListenerTouchOneByOne* _touchListener;        // 触摸监听器
};
