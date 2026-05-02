#include "StackController.h"

StackController::StackController()
    : _view(nullptr)
    , _trayView(nullptr)
    , _gameModel(nullptr)
    , _undoManager(nullptr)
    , _onOperationCallback(nullptr)
{
}

void StackController::setOperationCallback(const std::function<void()>& callback)
{
    _onOperationCallback = callback;
}

void StackController::init(StackView* view, TrayView* trayView, GameModel* model, UndoManager* undoManager)
{
    _view = view;
    _trayView = trayView;
    _gameModel = model;
    _undoManager = undoManager;

    // 注册视图回调
    _view->setDrawCallback([this]() {
        drawCard();
    });
}

bool StackController::drawCard()
{
    if (!_gameModel || !_view || !_undoManager)
    {
        return false;
    }

    if (_gameModel->stackCards.empty())
    {
        return false;
    }

    // 取出备用牌堆顶部牌
    CardModel drawnCard = _gameModel->stackCards.back();
    _gameModel->stackCards.pop_back();

    // 记录 Undo
    UndoModel undoRecord;
    undoRecord.cardId = drawnCard.cardId;
    undoRecord.fromPosition = drawnCard.position;
    undoRecord.fromZone = UZ_STACK;
    undoRecord.toZone = UZ_TRAY;
    undoRecord.replacedCardId = -1;
    undoRecord.description = "Draw from stack";
    undoRecord.suit = static_cast<int>(drawnCard.suit);
    undoRecord.face = static_cast<int>(drawnCard.face);
    undoRecord.replacedCardSuit = -1;
    undoRecord.replacedCardFace = -1;
    _undoManager->push(undoRecord);

    // 更新 model
    drawnCard.isFaceUp = true;
    drawnCard.isInStack = false;
    drawnCard.isInTray = true;
    _gameModel->trayCards.push_back(drawnCard);

    // 视图：创建 CardView 并添加到 TrayView
    CardView* cardView = CardView::create(&_gameModel->trayCards.back());
    if (cardView)
    {
        _trayView->addCardToTray(cardView, true);
    }

    // 更新牌堆剩余数量
    _view->updateCount(static_cast<int>(_gameModel->stackCards.size()));

    if (_onOperationCallback) _onOperationCallback();

    return true;
}
