#include "CardView.h"
#include "configs/models/CardResConfig.h"

USING_NS_CC;

CardView* CardView::create(const CardModel* model)
{
    CardView* view = new (std::nothrow) CardView();
    if (view && view->init())
    {
        view->setModel(model);
        view->autorelease();
        return view;
    }
    CC_SAFE_DELETE(view);
    return nullptr;
}

bool CardView::init()
{
    if (!Sprite::initWithFile(CardResConfig::getCardGeneralPath()))
    {
        return false;
    }

    _model = nullptr;
    _onClickCallback = nullptr;

    return true;
}

void CardView::setModel(const CardModel* model)
{
    _model = model;
    if (_model)
    {
        setPosition(_model->position);
        updateTexture();
    }
}

void CardView::updateTexture()
{
    if (!_model)
    {
        return;
    }

    // 移除旧的子节点（保留基础纹理不变）
    removeAllChildren();

    if (_model->isFaceUp)
    {
        // 添加点数子精灵
        std::string numPath = CardResConfig::getNumberTexturePath(
            static_cast<int>(_model->face),
            static_cast<int>(_model->suit),
            false);
        auto numSprite = Sprite::create(numPath);
        if (numSprite)
        {
            numSprite->setPosition(Vec2(getContentSize().width * 0.5f, getContentSize().height * 0.5f));
            addChild(numSprite);
        }

        // 添加花色子精灵
        std::string suitPath = CardResConfig::getSuitIconPath(static_cast<int>(_model->suit));
        auto suitSprite = Sprite::create(suitPath);
        if (suitSprite)
        {
            suitSprite->setPosition(Vec2(getContentSize().width * 0.5f, getContentSize().height * 0.25f));
            suitSprite->setScale(0.5f);
            addChild(suitSprite);
        }
    }
    // 背面只显示基础纹理（已在 initWithFile 中加载）
}

void CardView::flip(const std::function<void()>& callback)
{
    // 第一阶段：缩放到0
    auto scaleDown = ScaleTo::create(kMoveAnimationDuration * 0.5f, 0.0f, 1.0f);
    // 切换纹理的回调
    auto swapTex = CallFunc::create([this]() {
        if (_model)
        {
            // 临时翻转状态以展示翻牌效果（实际状态由 controller 修改）
            updateTexture();
        }
    });
    // 第二阶段：缩放回1
    auto scaleUp = ScaleTo::create(kMoveAnimationDuration * 0.5f, 1.0f, 1.0f);

    Sequence* seq = nullptr;
    if (callback)
    {
        auto cb = CallFunc::create(callback);
        seq = Sequence::create(scaleDown, swapTex, scaleUp, cb, nullptr);
    }
    else
    {
        seq = Sequence::create(scaleDown, swapTex, scaleUp, nullptr);
    }

    runAction(seq);
}

void CardView::moveToPosition(const Vec2& target, float duration)
{
    stopAllActions();
    auto moveAction = MoveTo::create(duration, target);
    runAction(moveAction);
}

void CardView::playMatchAnimation(const Vec2& target)
{
    moveToPosition(target, kMoveAnimationDuration);
}

void CardView::setClickCallback(const std::function<void(int cardId)>& callback)
{
    _onClickCallback = callback;
}

int CardView::getCardId() const
{
    if (_model)
    {
        return _model->cardId;
    }
    return -1;
}

