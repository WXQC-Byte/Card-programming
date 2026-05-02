#include "TrayView.h"

USING_NS_CC;

TrayView* TrayView::create()
{
    TrayView* view = new (std::nothrow) TrayView();
    if (view && view->init())
    {
        view->autorelease();
        return view;
    }
    CC_SAFE_DELETE(view);
    return nullptr;
}

bool TrayView::init()
{
    if (!Node::init())
    {
        return false;
    }

    _onCardClickCallback = nullptr;
    _touchListener = nullptr;

    _setupTouchListener();

    return true;
}

void TrayView::addCardToTray(CardView* cardView, bool animate)
{
    if (!cardView)
    {
        return;
    }

    addChild(cardView);

    float topY = getContentSize().height - cardView->getContentSize().height * 0.5f;
    float centerX = getContentSize().width * 0.5f;
    int cardCount = getChildrenCount();
    float targetY = topY - (cardCount - 1) * kTrayCardOffsetY;

    if (animate)
    {
        cardView->moveToPosition(Vec2(centerX, targetY));
    }
    else
    {
        cardView->setPosition(Vec2(centerX, targetY));
    }
}

void TrayView::replaceTopCard(CardView* newCard)
{
    if (!newCard)
    {
        return;
    }

    CardView* oldTop = getTopCardView();
    if (oldTop)
    {
        oldTop->removeFromParent();
    }

    addChild(newCard);

    float topY = getContentSize().height - newCard->getContentSize().height * 0.5f;
    float centerX = getContentSize().width * 0.5f;
    int cardCount = getChildrenCount();
    float targetY = topY - (cardCount - 1) * kTrayCardOffsetY;

    newCard->moveToPosition(Vec2(centerX, targetY));
}

void TrayView::moveCardToTop(CardView* card)
{
    if (!card)
    {
        return;
    }

    card->retain();
    card->removeFromParent();
    addChild(card);
    card->release();

    layoutCards();
}

CardView* TrayView::getCardViewById(int cardId)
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

void TrayView::setCardClickCallback(const std::function<void(int cardId)>& callback)
{
    _onCardClickCallback = callback;
}

CardView* TrayView::getTopCardView()
{
    const auto& children = getChildren();
    if (children.empty())
    {
        return nullptr;
    }
    return dynamic_cast<CardView*>(children.back());
}

void TrayView::_setupTouchListener()
{
    _touchListener = EventListenerTouchOneByOne::create();
    _touchListener->setSwallowTouches(false);

    _touchListener->onTouchBegan = [this](Touch* touch, Event* event) -> bool {
        Vec2 localPos = convertToNodeSpace(touch->getLocation());

        const auto& children = getChildren();
        for (auto it = children.rbegin(); it != children.rend(); ++it)
        {
            CardView* cardView = dynamic_cast<CardView*>(*it);
            if (cardView && cardView->isVisible())
            {
                Rect rect = cardView->getBoundingBox();
                if (rect.containsPoint(localPos) && _onCardClickCallback)
                {
                    _onCardClickCallback(cardView->getCardId());
                    return true;
                }
            }
        }
        return false;
    };

    _eventDispatcher->addEventListenerWithSceneGraphPriority(_touchListener, this);
}

void TrayView::layoutCards()
{
    float topY = getContentSize().height - kTrayCardOffsetY;
    float centerX = getContentSize().width * 0.5f;

    const auto& children = getChildren();
    int count = static_cast<int>(children.size());
    for (int i = 0; i < count; ++i)
    {
        CardView* cardView = dynamic_cast<CardView*>(children.at(i));
        if (cardView)
        {
            float targetY = topY - (count - 1 - i) * kTrayCardOffsetY;
            cardView->moveToPosition(Vec2(centerX, targetY));
        }
    }
}
