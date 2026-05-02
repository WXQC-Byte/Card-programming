#pragma once

#include "cocos2d.h"
#include "views/CardView.h"

/** 底牌区牌叠间距（下方牌露出的偏移量） */
const float kTrayCardOffsetY = 60.0f;

/**
 * TrayView — 底牌区视图
 * 显示底牌区中所有卡牌的垂直叠放。
 * 顶部牌完全可见，下方备选牌部分露出边缘以便点击。
 * 支持 MoveTo 动画替换顶部牌。
 */
class TrayView : public cocos2d::Node
{
public:
    /** 创建 TrayView */
    static TrayView* create();

    /** 初始化 */
    virtual bool init() override;

    /**
     * 添加一张牌到底牌区
     * @param cardView 卡牌视图
     * @param animate 是否播放动画
     */
    void addCardToTray(CardView* cardView, bool animate);

    /**
     * 替换顶部牌：新牌移入，旧牌移出
     * @param newCard 新顶部牌
     */
    void replaceTopCard(CardView* newCard);

    /**
     * Tray 内部翻牌替换：将指定备选牌移到顶部
     * @param card 被点击的备选牌
     */
    void moveCardToTop(CardView* card);

    /**
     * 根据 cardId 查找卡牌视图
     * @param cardId 卡牌id
     * @return 找到的 CardView，未找到返回 nullptr
     */
    CardView* getCardViewById(int cardId);

    /**
     * 注册卡牌点击回调
     * @param callback 当备选牌被点击时触发，参数为 cardId
     */
    void setCardClickCallback(const std::function<void(int cardId)>& callback);

    /** 获取顶部牌视图 */
    CardView* getTopCardView();

    /** 根据 model 顺序重新排列所有子节点并布局 */
    void layoutCards();

private:
    /** 初始化触摸事件 */
    void _setupTouchListener();

    std::function<void(int cardId)> _onCardClickCallback;      // 卡牌点击回调
    cocos2d::EventListenerTouchOneByOne* _touchListener;        // 触摸监听器
};
