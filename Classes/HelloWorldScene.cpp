#include "HelloWorldScene.h"

USING_NS_CC;

Scene* HelloWorld::createScene(const std::string& levelId)
{
    auto scene = HelloWorld::create();
    scene->initWithLevel(levelId);
    return scene;
}

HelloWorld::HelloWorld()
    : _gameController(nullptr)
{
}

HelloWorld::~HelloWorld()
{
    CC_SAFE_DELETE(_gameController);
}

bool HelloWorld::init()
{
    if (!Scene::init())
    {
        return false;
    }
    return true;
}

void HelloWorld::initWithLevel(const std::string& levelId)
{
    _levelId = levelId;

    _gameController = new GameController();
    if (!_gameController->startGame(levelId))
    {
        return;
    }

    GameView* gameView = _gameController->getGameView();
    if (gameView)
    {
        this->addChild(gameView);
    }

    _setupTestKeyboard();
}

void HelloWorld::_setupTestKeyboard()
{
    auto keyboardListener = EventListenerKeyboard::create();

    keyboardListener->onKeyPressed = [this](EventKeyboard::KeyCode keyCode, Event* event) {
        switch (keyCode)
        {
        case EventKeyboard::KeyCode::KEY_1:
            _gameController->testClickPlayfieldCard(0);
            break;
        case EventKeyboard::KeyCode::KEY_2:
            _gameController->testClickPlayfieldCard(1);
            break;
        case EventKeyboard::KeyCode::KEY_3:
            _gameController->testClickPlayfieldCard(2);
            break;
        case EventKeyboard::KeyCode::KEY_4:
            _gameController->testClickPlayfieldCard(3);
            break;
        case EventKeyboard::KeyCode::KEY_5:
            _gameController->testClickPlayfieldCard(4);
            break;
        case EventKeyboard::KeyCode::KEY_S:
            _gameController->testClickStack();
            break;
        case EventKeyboard::KeyCode::KEY_T:
            _gameController->testClickTrayCard(0);
            break;
        case EventKeyboard::KeyCode::KEY_U:
            _gameController->handleUndo();
            break;
        case EventKeyboard::KeyCode::KEY_R:
            _gameController->restartGame();
            break;
        case EventKeyboard::KeyCode::KEY_P:
            _gameController->testPrintState();
            break;
        default:
            break;
        }
    };

    _eventDispatcher->addEventListenerWithSceneGraphPriority(keyboardListener, this);
}
