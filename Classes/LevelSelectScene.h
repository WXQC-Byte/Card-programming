#pragma once

#include "cocos2d.h"
#include <vector>
#include <string>

struct LevelInfo
{
    std::string levelId;
    std::string displayName;
};

class LevelSelectScene : public cocos2d::Scene
{
public:
    static cocos2d::Scene* createScene();
    virtual bool init() override;

    CREATE_FUNC(LevelSelectScene);

private:
    /**
     * Create a level button at the specified position
     * @param info Level information
     * @param posY Vertical position for this button
     */
    cocos2d::MenuItemLabel* _createLevelButton(const LevelInfo& info, float posY);

    /** Available levels — add new levels here */
    std::vector<LevelInfo> _levels;
};
