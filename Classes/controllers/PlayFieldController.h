#pragma once

#include "models/GameModel.h"
#include "views/PlayFieldView.h"
#include "managers/UndoManager.h"

class TrayController;

/**
 * PlayFieldController — 主牌区控制器
 * 处理主牌区卡牌点击事件：检查匹配条件 → 记录回退 → 更新模型 → 触发动画。
 * 持有视图、模型、回退管理器的指针，以及 TrayController 引用用于通知底牌替换。
 */
class PlayFieldController
{
public:
    PlayFieldController();

    /**
     * 初始化控制器
     * @param view 主牌区视图
     * @param model 游戏模型
     * @param undoManager 回退管理器
     * @param trayController 底牌区控制器（用于通知替换）
     */
    void init(PlayFieldView* view, GameModel* model,
              UndoManager* undoManager, TrayController* trayController);

    void setOperationCallback(const std::function<void()>& callback);

    bool handleCardClick(int cardId);

private:
    PlayFieldView* _view;
    GameModel* _gameModel;
    UndoManager* _undoManager;
    TrayController* _trayController;
    std::function<void()> _onOperationCallback;
};
