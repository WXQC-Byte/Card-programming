#pragma once

#include "models/GameModel.h"
#include "views/StackView.h"
#include "views/TrayView.h"
#include "managers/UndoManager.h"

/**
 * StackController — 备用牌堆控制器
 * 处理从备用牌堆抽牌的逻辑：检查牌堆 → 记录回退 → 更新模型 → 触发动画。
 */
class StackController
{
public:
    StackController();

    /**
     * 初始化控制器
     * @param view 备用牌堆视图
     * @param trayView 底牌区视图（抽牌后添加到此处）
     * @param model 游戏模型
     * @param undoManager 回退管理器
     */
    void init(StackView* view, TrayView* trayView, GameModel* model, UndoManager* undoManager);
    void setOperationCallback(const std::function<void()>& callback);
    bool drawCard();

private:
    StackView* _view;
    TrayView* _trayView;
    GameModel* _gameModel;
    UndoManager* _undoManager;
    std::function<void()> _onOperationCallback;
};
