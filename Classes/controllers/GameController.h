#pragma once

#include <string>
#include "models/GameModel.h"
#include "views/GameView.h"
#include "controllers/PlayFieldController.h"
#include "controllers/TrayController.h"
#include "controllers/StackController.h"
#include "managers/UndoManager.h"

class GameController
{
public:
    GameController();
    ~GameController();

    bool startGame(const std::string& levelId);
    bool restartGame();
    bool handleUndo();
    GameView* getGameView() const;

    // Test helpers
    void testClickPlayfieldCard(int index);
    void testClickStack();
    void testClickTrayCard(int index);
    void testPrintState();

private:
    GameModel* _loadAndGenerateModel(const std::string& levelId);
    void _createControllers();
    bool _createViewAndControllers();
    void _renderInitialCards();
    bool _removeCardFromTray(int cardId);
    void _cleanupGame();
    void _updateUndoButtonState();
    void _undoPlayfieldCard(const UndoModel& record, CardView* cardView);
    void _undoStackCard(const UndoModel& record, CardView* cardView);
    void _undoTrayCard(const UndoModel& record, CardView* cardView);
    void _restoreReplacedCard(const UndoModel& record);

    GameModel* _gameModel;
    GameView* _gameView;
    PlayFieldController* _playFieldController;
    TrayController* _trayController;
    StackController* _stackController;
    UndoManager* _undoManager;
    std::string _currentLevelId;
};
