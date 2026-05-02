#include "UndoManager.h"

UndoManager::UndoManager()
{
}

void UndoManager::push(const UndoModel& record)
{
    _undoStack.push_back(record);
}

UndoModel UndoManager::pop()
{
    if (_undoStack.empty())
    {
        return UndoModel();
    }

    UndoModel record = _undoStack.back();
    _undoStack.pop_back();
    return record;
}

bool UndoManager::canUndo() const
{
    return !_undoStack.empty();
}

void UndoManager::clear()
{
    _undoStack.clear();
}
