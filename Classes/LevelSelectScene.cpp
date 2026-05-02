#include "LevelSelectScene.h"
#include "HelloWorldScene.h"

USING_NS_CC;

Scene* LevelSelectScene::createScene()
{
    return LevelSelectScene::create();
}

bool LevelSelectScene::init()
{
    if (!Scene::init())
    {
        return false;
    }

    auto visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    // Background
    auto background = LayerColor::create(Color4B(20, 60, 30, 255),
                                         visibleSize.width, visibleSize.height);
    background->setPosition(Vec2::ZERO);
    addChild(background);

    // Title
    auto title = Label::createWithSystemFont("Card Match Game", "Arial", 48);
    title->setTextColor(Color4B::WHITE);
    title->setPosition(Vec2(visibleSize.width * 0.5f, visibleSize.height * 0.85f));
    addChild(title);

    auto subtitle = Label::createWithSystemFont("Select a Level", "Arial", 32);
    subtitle->setTextColor(Color4B(200, 200, 200, 255));
    subtitle->setPosition(Vec2(visibleSize.width * 0.5f, visibleSize.height * 0.78f));
    addChild(subtitle);

    // Define levels — to add a new level, just add an entry here and create the JSON file
    _levels = {
        {"level1", "Level 1 - First Steps"},
        {"level2", "Level 2 - Challenge"},
    };

    // Create level buttons
    auto menu = Menu::create();
    menu->setPosition(Vec2::ZERO);

    float startY = visibleSize.height * 0.6f;
    float spacing = 80.0f;

    for (size_t i = 0; i < _levels.size(); ++i)
    {
        float posY = startY - i * spacing;
        auto btn = _createLevelButton(_levels[i], posY);
        if (btn)
        {
            menu->addChild(btn);
        }
    }

    addChild(menu);

    return true;
}

MenuItemLabel* LevelSelectScene::_createLevelButton(const LevelInfo& info, float posY)
{
    auto visibleSize = Director::getInstance()->getVisibleSize();

    auto label = Label::createWithSystemFont(info.displayName, "Arial", 36);
    label->setTextColor(Color4B(255, 255, 200, 255));

    auto item = MenuItemLabel::create(label, [info](Ref* sender) {
        CCLOG("Level selected: %s", info.levelId.c_str());
        auto gameScene = HelloWorld::createScene(info.levelId);
        Director::getInstance()->replaceScene(
            TransitionFade::create(0.5f, gameScene, Color3B::BLACK));
    });

    item->setPosition(Vec2(visibleSize.width * 0.5f, posY));
    return item;
}
