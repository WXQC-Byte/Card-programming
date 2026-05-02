#include "LevelConfigLoader.h"
#include "cocos2d.h"
#include "json/document.h"
#include "json/error/en.h"

const std::string LevelConfigLoader::kLevelsDir = "levels/";

LevelConfig LevelConfigLoader::loadLevelConfig(const std::string& levelId)
{
    LevelConfig config;

    std::string filePath = kLevelsDir + levelId + ".json";
    std::string jsonStr = cocos2d::FileUtils::getInstance()->getStringFromFile(filePath);

    if (jsonStr.empty())
    {
        CCLOG("LevelConfigLoader: Failed to read file: %s", filePath.c_str());
        return config;
    }

    rapidjson::Document doc;
    doc.Parse<rapidjson::kParseDefaultFlags>(jsonStr.c_str());

    if (doc.HasParseError())
    {
        CCLOG("LevelConfigLoader: JSON parse error at offset %zu: %s",
              doc.GetErrorOffset(),
              rapidjson::GetParseError_En(doc.GetParseError()));
        return config;
    }

    // 解析 Playfield 数组
    if (doc.HasMember("Playfield") && doc["Playfield"].IsArray())
    {
        const rapidjson::Value& playfieldArr = doc["Playfield"];
        for (rapidjson::SizeType i = 0; i < playfieldArr.Size(); ++i)
        {
            const rapidjson::Value& item = playfieldArr[i];
            CardConfig cardConfig;
            cardConfig.cardFace = item["CardFace"].GetInt();
            cardConfig.cardSuit = item["CardSuit"].GetInt();

            const rapidjson::Value& pos = item["Position"];
            cardConfig.posX = pos["x"].GetFloat();
            cardConfig.posY = pos["y"].GetFloat();

            config.playfieldCards.push_back(cardConfig);
        }
    }

    // 解析 Stack 数组
    if (doc.HasMember("Stack") && doc["Stack"].IsArray())
    {
        const rapidjson::Value& stackArr = doc["Stack"];
        for (rapidjson::SizeType i = 0; i < stackArr.Size(); ++i)
        {
            const rapidjson::Value& item = stackArr[i];
            CardConfig cardConfig;
            cardConfig.cardFace = item["CardFace"].GetInt();
            cardConfig.cardSuit = item["CardSuit"].GetInt();

            const rapidjson::Value& pos = item["Position"];
            cardConfig.posX = pos["x"].GetFloat();
            cardConfig.posY = pos["y"].GetFloat();

            config.stackCards.push_back(cardConfig);
        }
    }

    CCLOG("LevelConfigLoader: Loaded %zu playfield cards, %zu stack cards from %s",
          config.playfieldCards.size(), config.stackCards.size(), filePath.c_str());

    return config;
}
