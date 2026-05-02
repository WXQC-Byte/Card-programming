#include "PlayFieldView.h"

USING_NS_CC;

PlayFieldView* PlayFieldView::create()
{
    PlayFieldView* view = new (std::nothrow) PlayFieldView();
    if (view && view->init())
    {
        view->autorelease();
        return view;
    }
    CC_SAFE_DELETE(view);
    return nullptr;
}

bool PlayFieldView::init()
{
    if (!Node::init())
    {
        return false;
    }

    setContentSize(Size(kPlayfieldWidth, kPlayfieldHeight));
    setAnchorPoint(Vec2(0, 0));

    _onCardClickCallback = nullptr;
    _touchListener = nullptr;

    _setupTouchListener();

    return true;
}

void PlayFieldView::addCard(CardView* cardView)
{
    if (!cardView)
    {
        return;
    }
    addChild(cardView);
}

CardView* PlayFieldView::removeCard(int cardId)
{
    CardView* cardView = getCardViewById(cardId);
    if (cardView)
    {
        cardView->removeFromParent();
    }
    return cardView;
}

CardView* PlayFieldView::getCardAt(const Vec2& point)
{
    const auto& children = getChildren();
    for (auto it = children.rbegin(); it != children.rend(); ++it)
    {
        CardView* cardView = dynamic_cast<CardView*>(*it);
        if (cardView && cardView->isVisible())
        {
            Rect rect = cardView->getBoundingBox();
            if (rect.containsPoint(point))
            {
                return cardView;
            }
        }
    }
    return nullptr;
}

CardView* PlayFieldView::getCardViewById(int cardId)
{
    for (auto* child : getChildren())
    {
        CardView* cardView = dynamic_cast<CardView*>(child);
        if (cardView && cardView->getCardId() == cardId)
        {
            return cardView;
        }
    }
    return nullptr;
}

void PlayFieldView::setCardClickCallback(const std::function<void(int cardId)>& callback)
{
    _onCardClickCallback = callback;
}

void PlayFieldView::_setupTouchListener()
{
    _touchListener = EventListenerTouchOneByOne::create();
    _touchListener->setSwallowTouches(false);

    _touchListener->onTouchBegan = [this](Touch* touch, Event* event) -> bool {
        Vec2 localPos = convertToNodeSpace(touch->getLocation());
        CardView* cardView = getCardAt(localPos);

        if (cardView && cardView->getCardId() >= 0 && _onCardClickCallback)
        {
            _onCardClickCallback(cardView->getCardId());
            return true;
        }
        return false;
    };

    _eventDispatcher->addEventListenerWithSceneGraphPriority(_touchListener, this);
}
