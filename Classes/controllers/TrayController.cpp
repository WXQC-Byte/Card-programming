#include "TrayController.h"
#include "views/CardView.h"

TrayController::TrayController()
    : _view(nullptr)
    , _gameModel(nullptr)
    , _undoManager(nullptr)
    , _onOperationCallback(nullptr)
{
}

void TrayController::setOperationCallback(const std::function<void()>& callback)
{
    _onOperationCallback = callback;
}

void TrayController::init(TrayView* view, GameModel* model, UndoManager* undoManager)
{
    _view = view;
    _gameModel = model;
    _undoManager = undoManager;

    _view->setCardClickCallback([this](int cardId) {
        handleTrayCardClick(cardId);
    });
}

bool TrayController::handleTrayCardClick(int cardId)
{
    if (!_gameModel || !_view || !_undoManager)
    {
        return false;
    }

    CardModel* clickedCard = _gameModel->getTrayCardById(cardId);
    CardModel* trayTopCard = _gameModel->getTrayTopCard();

    if (!clickedCard || !trayTopCard)
    {
        return false;
    }
    if (clickedCard->cardId == trayTopCard->cardId)
    {
        return false;
    }

    // Get CardView BEFORE erasing model (otherwise _model is dangling)
    CardView* cardView = _view->getCardViewById(cardId);
    if (!cardView)
    {
        return false;
    }

    // Record undo
    UndoModel undoRecord;
    undoRecord.cardId = clickedCard->cardId;
    undoRecord.fromPosition = cardView->getPosition();
    undoRecord.toPosition = _view->getTopCardView()->getPosition();
    undoRecord.fromZone = UZ_TRAY;
    undoRecord.toZone = UZ_TRAY;
    undoRecord.replacedCardId = trayTopCard->cardId;
    undoRecord.description = "Tray flip replace";
    undoRecord.suit = static_cast<int>(clickedCard->suit);
    undoRecord.face = static_cast<int>(clickedCard->face);
    undoRecord.replacedCardSuit = static_cast<int>(trayTopCard->suit);
    undoRecord.replacedCardFace = static_cast<int>(trayTopCard->face);
    _undoManager->push(undoRecord);

    // Move clicked card to end of trayCards (becomes new top)
    for (auto it = _gameModel->trayCards.begin(); it != _gameModel->trayCards.end(); ++it)
    {
        if (it->cardId == cardId)
        {
            CardModel card = *it;
            _gameModel->trayCards.erase(it);
            _gameModel->trayCards.push_back(card);
            break;
        }
    }

    // Update CardView's model pointer and animate
    cardView->setModel(&_gameModel->trayCards.back());
    _view->moveCardToTop(cardView);

    if (_onOperationCallback) _onOperationCallback();

    return true;
}

void TrayController::replaceTrayWithPlayfieldCard(CardModel* card, CardView* cardView)
{
    if (!_gameModel || !_view || !_undoManager || !card || !cardView)
    {
        return;
    }

    CardModel* oldTop = _gameModel->getTrayTopCard();
    CardView* topCardView = _view->getTopCardView();

    // Record undo
    UndoModel undoRecord;
    undoRecord.cardId = card->cardId;
    undoRecord.fromPosition = cardView->getPosition();
    undoRecord.toPosition = oldTop ? topCardView->getPosition() : cocos2d::Vec2::ZERO;
    undoRecord.fromZone = UZ_PLAYFIELD;
    undoRecord.toZone = UZ_TRAY;
    undoRecord.replacedCardId = oldTop ? oldTop->cardId : -1;
    undoRecord.description = "Playfield match to Tray";
    undoRecord.suit = static_cast<int>(card->suit);
    undoRecord.face = static_cast<int>(card->face);
    undoRecord.replacedCardSuit = oldTop ? static_cast<int>(oldTop->suit) : -1;
    undoRecord.replacedCardFace = oldTop ? static_cast<int>(oldTop->face) : -1;
    _undoManager->push(undoRecord);

    // Copy before erasing (card pointer becomes invalid after erase)
    CardModel cardCopy = *card;

    for (auto it = _gameModel->playfieldCards.begin(); it != _gameModel->playfieldCards.end(); ++it)
    {
        if (it->cardId == card->cardId)
        {
            _gameModel->playfieldCards.erase(it);
            break;
        }
    }

    if (oldTop)
    {
        _gameModel->trayCards.pop_back();
    }

    cardCopy.isInPlayfield = false;
    cardCopy.isInTray = true;
    _gameModel->trayCards.push_back(cardCopy);

    cardView->setModel(&_gameModel->trayCards.back());

    _view->replaceTopCard(cardView);

    if (_onOperationCallback) _onOperationCallback();
}

float TrayController::getTopCardPositionY() const
{
    if (!_view)
    {
        return 0.0f;
    }

    CardView* topCard = _view->getTopCardView();
    if (topCard)
    {
        return topCard->getPositionY();
    }
    return _view->getContentSize().height - 100.0f;
}
