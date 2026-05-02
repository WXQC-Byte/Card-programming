#include "GameView.h"
USING_NS_CC;

GameView* GameView::create()
{
    GameView* view = new (std::nothrow) GameView();
    if (view && view->init())
    {
        view->autorelease();
        return view;
    }
    CC_SAFE_DELETE(view);
    return nullptr;
}

bool GameView::init()
{
    if (!Node::init())
    {
        return false;
    }

    setContentSize(Size(kGameViewWidth, kGameViewHeight));
    setAnchorPoint(Vec2(0, 0));

    _playFieldView = nullptr;
    _trayView = nullptr;
    _stackView = nullptr;
    _undoItem = nullptr;
    _restartItem = nullptr;
    _backItem = nullptr;
    _undoLabel = nullptr;
    _restartLabel = nullptr;
    _backLabel = nullptr;
    _onUndoCallback = nullptr;
    _onRestartCallback = nullptr;
    _onBackCallback = nullptr;

    initUI();

    return true;
}

void GameView::initUI()
{
    auto background = LayerColor::create(Color4B(34, 100, 50, 255),
                                         kGameViewWidth, kGameViewHeight);
    background->setPosition(Vec2::ZERO);
    addChild(background);

    // Playfield (top 1500px)
    _playFieldView = PlayFieldView::create();
    _playFieldView->setPosition(Vec2(0, kBottomAreaHeight));
    addChild(_playFieldView);

    // Tray (bottom left)
    _trayView = TrayView::create();
    _trayView->setContentSize(Size(kTrayAreaWidth, kBottomAreaHeight));
    _trayView->setPosition(Vec2(0, 0));
    addChild(_trayView);

    // Stack (bottom right)
    _stackView = StackView::create();
    _stackView->setContentSize(Size(kStackAreaWidth, kBottomAreaHeight));
    _stackView->setPosition(Vec2(kTrayAreaWidth, 0));
    addChild(_stackView);

    // Button dimensions and positions
    const float kBtnWidth = 160.0f;
    const float kBtnHeight = 50.0f;
    const float kBtnX = kGameViewWidth - kBtnWidth * 0.5f - 20.0f;
    const float kUndoY = 50.0f;
    const float kRestartY = 115.0f;
    const float kBackY = 180.0f;

    // Button backgrounds
    auto undoBg = LayerColor::create(Color4B(60, 60, 60, 230), kBtnWidth, kBtnHeight);
    undoBg->setPosition(Vec2(kBtnX - kBtnWidth * 0.5f, kUndoY - kBtnHeight * 0.5f));
    addChild(undoBg);

    auto restartBg = LayerColor::create(Color4B(60, 60, 60, 230), kBtnWidth, kBtnHeight);
    restartBg->setPosition(Vec2(kBtnX - kBtnWidth * 0.5f, kRestartY - kBtnHeight * 0.5f));
    addChild(restartBg);

    auto backBg = LayerColor::create(Color4B(60, 60, 60, 230), kBtnWidth, kBtnHeight);
    backBg->setPosition(Vec2(kBtnX - kBtnWidth * 0.5f, kBackY - kBtnHeight * 0.5f));
    addChild(backBg);

    // Create labels and menu items (labels are owned by MenuItemLabel, not added separately)
    _undoLabel = Label::createWithSystemFont("Undo", "Arial", 32);
    _undoLabel->setTextColor(Color4B(128, 128, 128, 255));

    _restartLabel = Label::createWithSystemFont("Restart", "Arial", 32);
    _restartLabel->setTextColor(Color4B::YELLOW);

    _backLabel = Label::createWithSystemFont("Back", "Arial", 32);
    _backLabel->setTextColor(Color4B(200, 200, 255, 255));

    _undoItem = MenuItemLabel::create(_undoLabel, [this](Ref*) {
        if (_onUndoCallback) _onUndoCallback();
    });
    _undoItem->setPosition(Vec2(kBtnX, kUndoY));

    _restartItem = MenuItemLabel::create(_restartLabel, [this](Ref*) {
        if (_onRestartCallback) _onRestartCallback();
    });
    _restartItem->setPosition(Vec2(kBtnX, kRestartY));

    _backItem = MenuItemLabel::create(_backLabel, [this](Ref*) {
        if (_onBackCallback) _onBackCallback();
    });
    _backItem->setPosition(Vec2(kBtnX, kBackY));

    auto menu = Menu::create(_undoItem, _restartItem, _backItem, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu);
}

void GameView::setUndoCallback(const std::function<void()>& callback)
{
    _onUndoCallback = callback;
}

void GameView::setRestartCallback(const std::function<void()>& callback)
{
    _onRestartCallback = callback;
}

void GameView::setBackCallback(const std::function<void()>& callback)
{
    _onBackCallback = callback;
}

void GameView::setUndoEnabled(bool enabled)
{
    if (_undoLabel)
    {
        _undoLabel->setTextColor(enabled ? Color4B::WHITE : Color4B(128, 128, 128, 255));
    }
    if (_undoItem)
    {
        _undoItem->setEnabled(enabled);
    }
}

PlayFieldView* GameView::getPlayFieldView() const
{
    return _playFieldView;
}

TrayView* GameView::getTrayView() const
{
    return _trayView;
}

StackView* GameView::getStackView() const
{
    return _stackView;
}
