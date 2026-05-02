#include "GameController.h"
#include "configs/loaders/LevelConfigLoader.h"
#include "services/GameModelGenerator.h"
#include "LevelSelectScene.h"

GameController::GameController()
    : _gameModel(nullptr)
    , _gameView(nullptr)
    , _playFieldController(nullptr)
    , _trayController(nullptr)
    , _stackController(nullptr)
    , _undoManager(nullptr)
{
}

GameController::~GameController()
{
    _cleanupGame();
}

GameView* GameController::getGameView() const
{
    return _gameView;
}

void GameController::_cleanupGame()
{
    CC_SAFE_DELETE(_playFieldController);
    CC_SAFE_DELETE(_trayController);
    CC_SAFE_DELETE(_stackController);
    CC_SAFE_DELETE(_undoManager);
    CC_SAFE_DELETE(_gameModel);
    _gameView = nullptr;
}

void GameController::_updateUndoButtonState()
{
    if (_gameView && _undoManager)
    {
        _gameView->setUndoEnabled(_undoManager->canUndo());
    }
}

GameModel* GameController::_loadAndGenerateModel(const std::string& levelId)
{
    LevelConfig config = LevelConfigLoader::loadLevelConfig(levelId);
    if (config.playfieldCards.empty() && config.stackCards.empty())
    {
        return nullptr;
    }
    return GameModelGenerator::generate(config);
}

void GameController::_createControllers()
{
    _undoManager = new UndoManager();
    _trayController = new TrayController();
    _stackController = new StackController();
    _playFieldController = new PlayFieldController();
}

bool GameController::_createViewAndControllers()
{
    _gameView = GameView::create();
    if (!_gameView)
    {
        return false;
    }

    auto onOp = [this]() { _updateUndoButtonState(); };

    _trayController->init(_gameView->getTrayView(), _gameModel, _undoManager);
    _trayController->setOperationCallback(onOp);
    _stackController->init(_gameView->getStackView(), _gameView->getTrayView(),
                           _gameModel, _undoManager);
    _stackController->setOperationCallback(onOp);
    _playFieldController->init(_gameView->getPlayFieldView(), _gameModel,
                               _undoManager, _trayController);
    _playFieldController->setOperationCallback(onOp);

    _gameView->setUndoCallback([this]() {
        handleUndo();
    });
    _gameView->setRestartCallback([this]() {
        restartGame();
    });
    _gameView->setBackCallback([this]() {
        auto scene = LevelSelectScene::createScene();
        cocos2d::Director::getInstance()->replaceScene(scene);
    });

    _updateUndoButtonState();

    return true;
}

void GameController::_renderInitialCards()
{
    for (auto& card : _gameModel->playfieldCards)
    {
        CardView* cardView = CardView::create(&card);
        if (cardView)
        {
            _gameView->getPlayFieldView()->addCard(cardView);
        }
    }

    for (auto& card : _gameModel->trayCards)
    {
        CardView* cardView = CardView::create(&card);
        if (cardView)
        {
            _gameView->getTrayView()->addCardToTray(cardView, false);
        }
    }

    _gameView->getStackView()->updateCount(
        static_cast<int>(_gameModel->stackCards.size()));
}

bool GameController::startGame(const std::string& levelId)
{
    _currentLevelId = levelId;

    GameModelGenerator::resetIdCounter();
    _gameModel = _loadAndGenerateModel(levelId);
    if (!_gameModel)
    {
        return false;
    }

    _createControllers();

    if (!_createViewAndControllers())
    {
        return false;
    }

    _renderInitialCards();

    return true;
}

bool GameController::restartGame()
{
    if (!_gameView || _currentLevelId.empty())
    {
        return false;
    }

    // Remove old view from scene
    _gameView->removeFromParent();

    // Clean up old state
    CC_SAFE_DELETE(_playFieldController);
    CC_SAFE_DELETE(_trayController);
    CC_SAFE_DELETE(_stackController);
    CC_SAFE_DELETE(_undoManager);
    CC_SAFE_DELETE(_gameModel);

    // Reload from the same JSON level
    GameModelGenerator::resetIdCounter();
    _gameModel = _loadAndGenerateModel(_currentLevelId);
    if (!_gameModel)
    {
        return false;
    }

    _createControllers();

    _gameView = GameView::create();
    if (!_gameView)
    {
        return false;
    }

    auto onOp = [this]() { _updateUndoButtonState(); };

    _trayController->init(_gameView->getTrayView(), _gameModel, _undoManager);
    _trayController->setOperationCallback(onOp);
    _stackController->init(_gameView->getStackView(), _gameView->getTrayView(),
                           _gameModel, _undoManager);
    _stackController->setOperationCallback(onOp);
    _playFieldController->init(_gameView->getPlayFieldView(), _gameModel,
                               _undoManager, _trayController);
    _playFieldController->setOperationCallback(onOp);

    _gameView->setUndoCallback([this]() { handleUndo(); });
    _gameView->setRestartCallback([this]() { restartGame(); });
    _gameView->setBackCallback([this]() {
        auto scene = LevelSelectScene::createScene();
        cocos2d::Director::getInstance()->replaceScene(scene);
    });

    _renderInitialCards();

    auto scene = cocos2d::Director::getInstance()->getRunningScene();
    if (scene)
    {
        scene->addChild(_gameView);
    }

    return true;
}

bool GameController::_removeCardFromTray(int cardId)
{
    for (auto it = _gameModel->trayCards.begin(); it != _gameModel->trayCards.end(); ++it)
    {
        if (it->cardId == cardId)
        {
            _gameModel->trayCards.erase(it);
            return true;
        }
    }
    return false;
}

void GameController::_undoPlayfieldCard(const UndoModel& record, CardView* cardView)
{
    CardModel restoredCard;
    restoredCard.cardId = record.cardId;
    restoredCard.suit = static_cast<CardSuitType>(record.suit);
    restoredCard.face = static_cast<CardFaceType>(record.face);
    restoredCard.position = record.fromPosition;
    restoredCard.isFaceUp = true;
    restoredCard.isInPlayfield = true;
    restoredCard.isInTray = false;
    restoredCard.isInStack = false;
    _gameModel->playfieldCards.push_back(restoredCard);

    if (cardView)
    {
        cardView->retain();
        cardView->removeFromParent();
        _gameView->getPlayFieldView()->addCard(cardView);
        cardView->setModel(&_gameModel->playfieldCards.back());
        cardView->moveToPosition(record.fromPosition);
        cardView->release();
    }
}

void GameController::_undoStackCard(const UndoModel& record, CardView* cardView)
{
    CardModel restoredCard;
    restoredCard.cardId = record.cardId;
    restoredCard.suit = static_cast<CardSuitType>(record.suit);
    restoredCard.face = static_cast<CardFaceType>(record.face);
    restoredCard.position = record.fromPosition;
    restoredCard.isFaceUp = false;
    restoredCard.isInPlayfield = false;
    restoredCard.isInTray = false;
    restoredCard.isInStack = true;
    _gameModel->stackCards.push_back(restoredCard);

    if (cardView)
    {
        cardView->removeFromParent();
    }
}

void GameController::_undoTrayCard(const UndoModel& record, CardView* cardView)
{
    if (!cardView)
    {
        return;
    }

    CardModel movedCard;
    movedCard.cardId = record.cardId;
    movedCard.suit = static_cast<CardSuitType>(record.suit);
    movedCard.face = static_cast<CardFaceType>(record.face);
    movedCard.position = record.fromPosition;
    movedCard.isFaceUp = true;
    movedCard.isInTray = true;

    auto insertPos = _gameModel->trayCards.end();
    TrayView* trayView = _gameView->getTrayView();
    for (auto it = _gameModel->trayCards.begin(); it != _gameModel->trayCards.end(); ++it)
    {
        CardView* cv = trayView->getCardViewById(it->cardId);
        if (cv && cv->getPositionY() > record.fromPosition.y)
        {
            insertPos = it;
            break;
        }
    }
    auto insertedIt = _gameModel->trayCards.insert(insertPos, movedCard);

    cardView->setModel(&(*insertedIt));

    for (const auto& model : _gameModel->trayCards)
    {
        CardView* cv = trayView->getCardViewById(model.cardId);
        if (cv)
        {
            cv->retain();
            cv->removeFromParent();
            trayView->addChild(cv);
            cv->release();
        }
    }
    trayView->layoutCards();
}

void GameController::_restoreReplacedCard(const UndoModel& record)
{
    if (record.replacedCardId < 0)
    {
        return;
    }

    CardModel* existing = _gameModel->getCardById(record.replacedCardId);
    if (existing)
    {
        return;
    }

    CardModel replacedCard;
    replacedCard.cardId = record.replacedCardId;
    replacedCard.suit = static_cast<CardSuitType>(record.replacedCardSuit);
    replacedCard.face = static_cast<CardFaceType>(record.replacedCardFace);
    replacedCard.isFaceUp = true;
    replacedCard.isInTray = true;
    _gameModel->trayCards.push_back(replacedCard);

    CardView* cardView = CardView::create(&_gameModel->trayCards.back());
    if (cardView)
    {
        _gameView->getTrayView()->addCardToTray(cardView, false);
    }
}

bool GameController::handleUndo()
{
    if (!_undoManager || !_undoManager->canUndo())
    {
        _updateUndoButtonState();
        return false;
    }

    if (!_gameModel || !_gameView)
    {
        return false;
    }

    UndoModel record = _undoManager->pop();

    CardModel* movedCard = _gameModel->getTrayCardById(record.cardId);
    if (!movedCard && record.fromZone != UZ_STACK)
    {
        _updateUndoButtonState();
        return false;
    }

    CardView* cardView = _gameView->getTrayView()->getCardViewById(record.cardId);

    _removeCardFromTray(record.cardId);

    if (record.fromZone == UZ_PLAYFIELD)
    {
        _undoPlayfieldCard(record, cardView);
    }
    else if (record.fromZone == UZ_STACK)
    {
        _undoStackCard(record, cardView);
    }
    else if (record.fromZone == UZ_TRAY)
    {
        _undoTrayCard(record, cardView);
    }

    _restoreReplacedCard(record);

    _gameView->getStackView()->updateCount(
        static_cast<int>(_gameModel->stackCards.size()));

    _updateUndoButtonState();

    return true;
}

// ========== Test Helpers ==========

void GameController::testClickPlayfieldCard(int index)
{
    if (!_gameModel || !_playFieldController) return;

    int i = 0;
    for (auto& card : _gameModel->playfieldCards)
    {
        if (i == index)
        {
            CCLOG("TEST: Click playfield card %d (id=%d face=%d)", index, card.cardId, card.face);
            _playFieldController->handleCardClick(card.cardId);
            _updateUndoButtonState();
            return;
        }
        ++i;
    }
}

void GameController::testClickStack()
{
    if (!_stackController) return;
    CCLOG("TEST: Click stack (remaining=%d)",
          static_cast<int>(_gameModel->stackCards.size()));
    _stackController->drawCard();
    _updateUndoButtonState();
}

void GameController::testClickTrayCard(int index)
{
    if (!_gameModel || !_trayController) return;

    int i = 0;
    for (auto& card : _gameModel->trayCards)
    {
        if (i == index)
        {
            CCLOG("TEST: Click tray card %d (id=%d face=%d)", index, card.cardId, card.face);
            _trayController->handleTrayCardClick(card.cardId);
            _updateUndoButtonState();
            return;
        }
        ++i;
    }
}

void GameController::testPrintState()
{
    if (!_gameModel) return;

    CCLOG("========== Game State ==========");
    CCLOG("Playfield (%d cards):",
          static_cast<int>(_gameModel->playfieldCards.size()));
    for (auto& c : _gameModel->playfieldCards)
    {
        CCLOG("  id=%d face=%d suit=%d pos=(%.0f,%.0f)",
              c.cardId, c.face, c.suit, c.position.x, c.position.y);
    }
    CCLOG("Tray (%d cards):",
          static_cast<int>(_gameModel->trayCards.size()));
    for (auto& c : _gameModel->trayCards)
    {
        CCLOG("  id=%d face=%d suit=%d pos=(%.0f,%.0f)",
              c.cardId, c.face, c.suit, c.position.x, c.position.y);
    }
    CardModel* top = _gameModel->getTrayTopCard();
    if (top)
    {
        CCLOG("Tray top: id=%d face=%d pointValue=%d",
              top->cardId, top->face, top->getPointValue());
    }
    CCLOG("Stack (%d cards), CanUndo=%d",
          static_cast<int>(_gameModel->stackCards.size()),
          _undoManager ? (_undoManager->canUndo() ? 1 : 0) : -1);
    CCLOG("================================");
}
