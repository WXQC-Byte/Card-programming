#include "StackView.h"
#include "configs/models/CardResConfig.h"

USING_NS_CC;

StackView* StackView::create()
{
    StackView* view = new (std::nothrow) StackView();
    if (view && view->init())
    {
        view->autorelease();
        return view;
    }
    CC_SAFE_DELETE(view);
    return nullptr;
}

bool StackView::init()
{
    if (!Node::init())
    {
        return false;
    }

    _onDrawCallback = nullptr;
    _touchListener = nullptr;

    // 牌堆图标（使用卡牌通用底图作为牌堆外观）
    _stackIcon = Sprite::create(CardResConfig::getCardGeneralPath());
    if (_stackIcon)
    {
        _stackIcon->setPosition(Vec2(_stackIcon->getContentSize().width * 0.5f,
                                     _stackIcon->getContentSize().height * 0.5f + 40));
        addChild(_stackIcon);
    }

    // 剩余张数标签
    _countLabel = Label::createWithSystemFont("0", "Arial", 36);
    if (_countLabel)
    {
        _countLabel->setPosition(Vec2(getContentSize().width * 0.5f, 20));
        addChild(_countLabel);
    }

    _setupTouchListener();

    return true;
}

void StackView::updateCount(int remaining)
{
    if (_countLabel)
    {
        _countLabel->setString(std::to_string(remaining));
    }
    // 无牌时隐藏牌堆图标
    if (_stackIcon)
    {
        _stackIcon->setVisible(remaining > 0);
    }
}

void StackView::popCardToTray(CardView* card, const Vec2& trayTarget)
{
    if (!card)
    {
        return;
    }

    // 将牌从牌堆位置弹出
    Vec2 startPos = Vec2(getContentSize().width * 0.5f, getContentSize().height * 0.5f);
    card->setPosition(startPos);
    addChild(card);

    card->moveToPosition(trayTarget);
}

void StackView::setDrawCallback(const std::function<void()>& callback)
{
    _onDrawCallback = callback;
}

void StackView::_setupTouchListener()
{
    _touchListener = EventListenerTouchOneByOne::create();
    _touchListener->setSwallowTouches(false);

    _touchListener->onTouchBegan = [this](Touch* touch, Event* event) -> bool {
        Vec2 localPos = convertToNodeSpace(touch->getLocation());
        if (_stackIcon && _stackIcon->isVisible())
        {
            Rect rect = _stackIcon->getBoundingBox();
            if (rect.containsPoint(localPos) && _onDrawCallback)
            {
                _onDrawCallback();
                return true;
            }
        }
        return false;
    };

    _eventDispatcher->addEventListenerWithSceneGraphPriority(_touchListener, this);
}
