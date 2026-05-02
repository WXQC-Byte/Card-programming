#include "PlayFieldController.h"
#include "controllers/TrayController.h"
#include "services/MatchService.h"

PlayFieldController::PlayFieldController()
    : _view(nullptr)
    , _gameModel(nullptr)
    , _undoManager(nullptr)
    , _trayController(nullptr)
    , _onOperationCallback(nullptr)
{
}

void PlayFieldController::setOperationCallback(const std::function<void()>& callback)
{
    _onOperationCallback = callback;
}

void PlayFieldController::init(PlayFieldView* view, GameModel* model,
                               UndoManager* undoManager, TrayController* trayController)
{
    _view = view;
    _gameModel = model;
    _undoManager = undoManager;
    _trayController = trayController;

    _view->setCardClickCallback([this](int cardId) {
        handleCardClick(cardId);
    });
}

bool PlayFieldController::handleCardClick(int cardId)
{
    if (!_gameModel || !_view || !_trayController || !_undoManager)
    {
        return false;
    }

    CardModel* clickedCard = _gameModel->getPlayfieldCardById(cardId);
    CardModel* trayTopCard = _gameModel->getTrayTopCard();

    if (!clickedCard || !trayTopCard)
    {
        return false;
    }

    if (!clickedCard->isFaceUp)
    {
        return false;
    }

    if (!MatchService::canMatch(*clickedCard, *trayTopCard))
    {
        return false;
    }

    // Get CardView BEFORE removing from parent, retain to prevent premature free
    CardView* cardView = _view->getCardViewById(cardId);
    if (!cardView)
    {
        return false;
    }
    cardView->retain();
    _view->removeCard(cardId);

    _trayController->replaceTrayWithPlayfieldCard(clickedCard, cardView);
    cardView->release();

    if (_onOperationCallback) _onOperationCallback();

    return true;
}
