#pragma once

#include "models/GameModel.h"
#include "views/TrayView.h"
#include "managers/UndoManager.h"

/**
 * TrayController — 底牌区控制器
 * 处理底牌区翻牌替换逻辑（需求1）和接收主牌区匹配结果（需求2）。
 * 管理底牌区模型数据的更新和视图动画的触发。
 */
class TrayController
{
public:
    TrayController();

    void init(TrayView* view, GameModel* model, UndoManager* undoManager);
    void setOperationCallback(const std::function<void()>& callback);

    bool handleTrayCardClick(int cardId);
    void replaceTrayWithPlayfieldCard(CardModel* card, CardView* cardView);
    float getTopCardPositionY() const;

private:
    TrayView* _view;
    GameModel* _gameModel;
    UndoManager* _undoManager;
    std::function<void()> _onOperationCallback;
};
