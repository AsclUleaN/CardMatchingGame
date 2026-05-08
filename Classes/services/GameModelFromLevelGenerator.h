/**
 * GameModelFromLevelGenerator.h
 * 
 * 游戏模型生成服务类
 * 
 * 职责：
 * - 将静态关卡配置（LevelConfig）转换为运行时游戏数据（GameModel）
 * - 根据配置初始化桌面牌区域和手牌堆区域
 * - 设置初始游戏状态（顶部牌索引等）
 * 
 * 使用场景：
 * - 在游戏开始时，根据关卡配置生成初始游戏状态
 * - 在重新开始关卡时，重新生成游戏状态
 * 
 * 设计原则：
 * - 无状态服务：所有方法为静态方法，不持有任何数据
 * - 纯函数式：相同的输入总是产生相同的输出
 * - 单一职责：只负责配置到模型的转换，不包含其他业务逻辑
 * 
 * 转换逻辑：
 * 1. 从 LevelConfig 读取桌面牌配置数组
 * 2. 为每张桌面牌创建 CardModel 实例，并记录位置
 * 3. 从 LevelConfig 读取手牌堆配置数组
 * 4. 为每张手牌创建 CardModel 实例
 * 5. 设置初始顶部牌索引为 0（第一张手牌）
 * 6. 返回完整的 GameModel 实例
 */

#ifndef __GAME_MODEL_FROM_LEVEL_GENERATOR_H__
#define __GAME_MODEL_FROM_LEVEL_GENERATOR_H__

#include "../models/GameModel.h"
#include "../configs/models/LevelConfig.h"

/**
 * GameModelFromLevelGenerator 类
 * 
 * 提供静态方法将关卡配置转换为游戏运行时模型
 * 该类不应被实例化，所有方法都是静态的
 */
class GameModelFromLevelGenerator {
public:
    /**
     * 根据关卡配置生成游戏模型
     * 
     * 该方法执行以下转换步骤：
     * 1. 创建一个新的 GameModel 实例
     * 2. 遍历 LevelConfig 中的桌面牌配置数组
     *    - 为每张桌面牌创建 CardModel 实例
     *    - 将卡牌及其位置添加到 GameModel 的桌面牌列表
     * 3. 遍历 LevelConfig 中的手牌堆配置数组
     *    - 为每张手牌创建 CardModel 实例
     *    - 将卡牌添加到 GameModel 的手牌堆列表
     * 4. 设置初始顶部牌索引为 0（指向第一张手牌）
     * 5. 返回完整配置的 GameModel 指针
     * 
     * 注意事项：
     * - 返回的 GameModel 指针由调用者负责管理生命周期
     * - 如果配置为空或无效，返回一个空的 GameModel（无卡牌）
     * - 如果手牌堆为空，顶部牌索引设置为 -1（无效状态）
     * 
     * @param config 关卡配置对象，包含桌面牌和手牌堆的配置
     * @return 新创建的 GameModel 指针，调用者负责释放内存
     */
    static GameModel* generateGameModel(const LevelConfig& config);

private:
    /**
     * 私有构造函数
     * 
     * 防止该类被实例化
     * 该类只提供静态方法，不应创建实例
     */
    GameModelFromLevelGenerator() = delete;
    
    /**
     * 私有拷贝构造函数
     * 
     * 防止该类被拷贝
     */
    GameModelFromLevelGenerator(const GameModelFromLevelGenerator&) = delete;
    
    /**
     * 私有赋值运算符
     * 
     * 防止该类被赋值
     */
    GameModelFromLevelGenerator& operator=(const GameModelFromLevelGenerator&) = delete;
};

#endif // __GAME_MODEL_FROM_LEVEL_GENERATOR_H__
