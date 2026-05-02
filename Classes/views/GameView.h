#pragma once

#include "cocos2d.h"
#include "views/PlayFieldView.h"
#include "views/TrayView.h"
#include "views/StackView.h"

const float kGameViewWidth = 1080.0f;
const float kGameViewHeight = 2080.0f;
const float kBottomAreaHeight = 580.0f;
const float kTrayAreaWidth = 540.0f;
const float kStackAreaWidth = 540.0f;

class GameView : public cocos2d::Node
{
public:
    static GameView* create();
    virtual bool init() override;
    void initUI();

    void setUndoCallback(const std::function<void()>& callback);
    void setRestartCallback(const std::function<void()>& callback);
    void setBackCallback(const std::function<void()>& callback);
    void setUndoEnabled(bool enabled);

    PlayFieldView* getPlayFieldView() const;
    TrayView* getTrayView() const;
    StackView* getStackView() const;

private:
    PlayFieldView* _playFieldView;
    TrayView* _trayView;
    StackView* _stackView;
    cocos2d::MenuItemLabel* _undoItem;
    cocos2d::MenuItemLabel* _restartItem;
    cocos2d::MenuItemLabel* _backItem;
    cocos2d::Label* _undoLabel;
    cocos2d::Label* _restartLabel;
    cocos2d::Label* _backLabel;
    std::function<void()> _onUndoCallback;
    std::function<void()> _onRestartCallback;
    std::function<void()> _onBackCallback;
};
