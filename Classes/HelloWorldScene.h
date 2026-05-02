#pragma once

#include "cocos2d.h"
#include "controllers/GameController.h"

class HelloWorld : public cocos2d::Scene
{
public:
    static cocos2d::Scene* createScene(const std::string& levelId);

    HelloWorld();
    virtual ~HelloWorld();
    virtual bool init() override;
    void initWithLevel(const std::string& levelId);

    CREATE_FUNC(HelloWorld);

private:
    void _setupTestKeyboard();

    GameController* _gameController;
    std::string _levelId;
};
