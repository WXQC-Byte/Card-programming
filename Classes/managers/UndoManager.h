#pragma once

#include <vector>
#include "models/UndoModel.h"

/**
 * UndoManager — 回退管理器
 * 管理回退记录栈（LIFO），提供 push/pop/canUndo/clear 操作。
 * 作为 controller 的成员变量存在，禁止单例模式。
 * 只管理 UndoModel 数据，不执行回退动画（动画由 GameController 处理）。
 */
class UndoManager
{
public:
    UndoManager();

    /**
     * 压入一条回退记录
     * @param record 回退记录
     */
    void push(const UndoModel& record);

    /**
     * 弹出最近一条回退记录
     * @return 最近一条记录，栈空时返回空的 UndoModel
     */
    UndoModel pop();

    /** 是否有可回退记录 */
    bool canUndo() const;

    /** 清空所有回退记录 */
    void clear();

private:
    std::vector<UndoModel> _undoStack;  // 回退记录栈（最后一条为栈顶）
};
