/**
 * LevelConfigLoader.h
 * 
 * 关卡配置加载器类
 * 
 * 职责：
 * - 从 JSON 配置文件加载关卡配置数据
 * - 解析 JSON 格式并转换为 LevelConfig 对象
 * - 提供静态方法供外部调用
 * 
 * 使用场景：
 * - 游戏初始化时加载关卡配置
 * - 切换关卡时重新加载配置
 * 
 * JSON 配置文件格式：
 * {
 *   "levelId": 1,
 *   "playfield": [
 *     {
 *       "suit": "hearts",
 *       "face": "A",
 *       "position": { "x": 100, "y": 200 }
 *     },
 *     ...
 *   ],
 *   "stack": [
 *     {
 *       "suit": "clubs",
 *       "face": "2",
 *       "position": { "x": 300, "y": 400 }
 *     },
 *     ...
 *   ]
 * }
 */

#ifndef __LEVEL_CONFIG_LOADER_H__
#define __LEVEL_CONFIG_LOADER_H__

#include "../models/LevelConfig.h"
#include "json/document.h"
#include <string>

/**
 * LevelConfigLoader 类
 * 
 * 提供静态方法加载关卡配置
 * 无状态，所有方法为静态方法
 */
class LevelConfigLoader {
public:
    /**
     * 加载关卡配置
     * 
     * 从 Resources/configs/level_{levelId}.json 文件加载配置
     * 
     * @param levelId 关卡编号（例如：1 对应 level_1.json）
     * @return 加载成功返回 LevelConfig 对象指针，失败返回 nullptr
     * 
     * 注意：
     * - 调用者负责释放返回的指针
     * - 如果文件不存在或格式错误，返回 nullptr 并输出错误日志
     */
    static LevelConfig* loadLevelConfig(int levelId);
    
private:
    /**
     * 构造函数（私有，禁止实例化）
     */
    LevelConfigLoader() = delete;
    
    /**
     * 获取配置文件路径
     * 
     * @param levelId 关卡编号
     * @return 配置文件的完整路径
     */
    static std::string getConfigFilePath(int levelId);
    
    /**
     * 解析 JSON 文档并生成 LevelConfig
     * 
     * @param document JSON 文档对象
     * @return 解析成功返回 LevelConfig 对象指针，失败返回 nullptr
     */
    static LevelConfig* parseJsonDocument(const rapidjson::Document& document);
    
    /**
     * 解析花色字符串
     * 
     * @param suitStr 花色字符串（"clubs", "diamonds", "hearts", "spades"）
     * @return 对应的 CardSuitType 枚举值
     */
    static CardSuitType parseSuit(const std::string& suitStr);
    
    /**
     * 解析点数字符串
     * 
     * @param faceStr 点数字符串（"A", "2"-"10", "J", "Q", "K"）
     * @return 对应的 CardFaceType 枚举值
     */
    static CardFaceType parseFace(const std::string& faceStr);
    
    /**
     * 解析卡牌配置数组
     * 
     * @param cardsArray JSON 数组对象
     * @param config LevelConfig 对象引用
     * @param isPlayfield true 表示桌面牌，false 表示手牌堆
     * @return 解析成功返回 true，失败返回 false
     */
    static bool parseCardsArray(
        const rapidjson::Value& cardsArray,
        LevelConfig& config,
        bool isPlayfield
    );
    
    /**
     * 验证叠放位置的有效性
     * 
     * 检查具有相同 X 坐标的卡牌是否具有相同的 Y 坐标
     * 这确保了叠放卡牌的位置定义是一致的
     * 
     * @param config LevelConfig 对象引用
     * @return 验证成功返回 true，失败返回 false 并输出错误日志
     */
    static bool validateStackPositions(const LevelConfig& config);
};

#endif // __LEVEL_CONFIG_LOADER_H__
