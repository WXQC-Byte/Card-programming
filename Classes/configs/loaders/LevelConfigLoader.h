#pragma once

#include <string>
#include "configs/models/LevelConfig.h"

/**
 * LevelConfigLoader — 关卡配置加载器
 * 从JSON文件加载关卡配置，使用rapidjson解析。
 * 提供静态方法，不持有状态。
 */
class LevelConfigLoader
{
public:
    /**
     * 加载指定关卡的配置
     * @param levelId 关卡标识符（对应 Resources/levels/ 下的JSON文件名，不含扩展名）
     * @return LevelConfig 关卡配置对象；加载失败时返回空的LevelConfig
     */
    static LevelConfig loadLevelConfig(const std::string& levelId);

private:
    /** 关卡JSON文件所在目录 */
    static const std::string kLevelsDir;
};
