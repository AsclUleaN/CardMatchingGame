/**
 * PlayFieldController.h
 * 
 * 桌面牌区域控制器类
 * 
 * 职责：
 * - 处理桌面牌区域的用户交互（点击桌面牌）
 * - 验证桌面牌匹配操作的合法性（点数差为1）
 * - 协调 GameModel 和 PlayFieldView 之间的交互
 * - 记录桌面牌匹配操作到 UndoManager
 * - 触发匹配动画并在动画完成后更新状态
 * 
 * 使用场景：
 * - 作为 GameController 的成员，处理桌面区域的业务逻辑
 * - 响应 PlayFieldView 的点击事件
 * - 与 UndoManager 协作记录操作历史
 * 
 * 业务流程：
 * 1. 用户点击桌面牌
 * 2. PlayFieldView 触发点击回调
 * 3. PlayFieldController 验证匹配合法性
 * 4. 如果合法，记录操作到 UndoManager
 * 5. 播放匹配动画
 * 6. 动画完成后更新 GameModel
 * 7. 更新 PlayFieldView 显示
 * 
 * 设计原则：
 * - Controller 作为 Model 和 View 之间的唯一通信桥梁
 * - 不持有 View 的所有权，只持有引用
 * - 通过回调函数与 View 通信
 * - 函数不超过50行，保持代码简洁
 */

#ifndef __PLAYFIELD_CONTROLLER_H__
#define __PLAYFIELD_CONTROLLER_H__

#include "../models/GameModel.h"
#include "../views/PlayFieldView.h"
#include "../managers/UndoManager.h"

// 前向声明
class StackController;

/**
 * PlayFieldController 类
 * 
 * 处理桌面牌区域的业务逻辑和用户交互
 */
class PlayFieldController {
private:
    /**
     * 游戏模型指针
     * 用于查询和修改游戏状态
     * 注意：不拥有 GameModel 的所有权
     */
    GameModel* _gameModel;
    
    /**
     * 桌面视图指针
     * 用于更新显示和触发动画
     * 注意：不拥有 PlayFieldView 的所有权
     */
    PlayFieldView* _playfieldView;
    
    /**
     * 回退管理器指针
     * 用于记录操作历史
     * 注意：不拥有 UndoManager 的所有权
     */
    UndoManager* _undoManager;
    
    /**
     * 手牌堆控制器指针
     * 用于在桌面牌匹配后更新手牌区视图和回退按钮
     * 注意：不拥有 StackController 的所有权
     */
    StackController* _stackController;
    
    /**
     * 游戏控制器指针
     * 用于通知游戏完成
     * 注意：不拥有 GameController 的所有权
     */
    class GameController* _gameController;

public:
    /**
     * 构造函数
     * 
     * 创建桌面牌控制器并关联游戏模型
     * 
     * @param model 游戏模型指针（不能为 nullptr）
     * @param undoManager 回退管理器指针（不能为 nullptr）
     */
    PlayFieldController(GameModel* model, UndoManager* undoManager);
    
    /**
     * 析构函数
     */
    ~PlayFieldController();
    
    // 禁止拷贝和赋值
    PlayFieldController(const PlayFieldController&) = delete;
    PlayFieldController& operator=(const PlayFieldController&) = delete;
    
    // ==================== 初始化方法 ====================
    
    /**
     * 初始化视图并注册回调
     * 
     * 将 PlayFieldView 与 Controller 关联
     * 注册卡牌点击回调函数
     * 
     * 业务流程：
     * 1. 保存视图指针
     * 2. 注册点击回调，将点击事件转发到 handleCardClick
     * 
     * @param view 桌面视图指针（不能为 nullptr）
     * 
     * 使用示例：
     * @code
     * auto playfieldView = PlayFieldView::create(gameModel, resConfig);
     * playfieldController->initView(playfieldView);
     * @endcode
     */
    void initView(PlayFieldView* view);
    
    // ==================== 事件处理方法 ====================
    
    /**
     * 处理卡牌点击事件
     * 
     * 当用户点击桌面牌时调用此方法
     * 
     * 业务流程：
     * 1. 验证卡牌索引是否有效
     * 2. 检查卡牌是否可匹配（点数差为1）
     * 3. 如果可匹配，调用 replaceTrayWithPlayFieldCard 执行匹配逻辑
     * 4. 如果不可匹配，忽略点击（无操作）
     * 
     * @param cardIndex 被点击的桌面牌索引
     * 
     * 注意：
     * - 如果索引无效或卡牌不可匹配，此方法不执行任何操作
     * - 匹配判断逻辑：|topCard.rank - tableCard.rank| == 1
     */
    void handleCardClick(int cardIndex);
    
    // ==================== 业务逻辑方法 ====================
    
    /**
     * 执行桌面牌匹配逻辑
     * 
     * 将桌面牌与手牌顶部牌进行匹配，执行完整的匹配流程
     * 
     * 业务流程：
     * 1. 获取当前顶部牌和被匹配的桌面牌
     * 2. 创建 TableCardMatchOperation 操作对象
     * 3. 记录操作到 UndoManager
     * 4. 获取桌面牌的原始位置（用于回退动画）
     * 5. 播放匹配动画（桌面牌移动到手牌区顶部）
     * 6. 动画完成后：
     *    a. 将匹配的牌设置为新的顶部牌
     *    b. 从桌面移除该牌
     *    c. 更新视图显示
     * 
     * @param cardIndex 要匹配的桌面牌索引
     * 
     * 注意：
     * - 此方法假设卡牌已通过匹配验证
     * - 动画期间会禁用用户输入
     * - 动画时长为 200 毫秒
     * 
     * 使用示例：
     * @code
     * if (gameModel->isPlayfieldCardMatchable(cardIndex)) {
     *     replaceTrayWithPlayFieldCard(cardIndex);
     * }
     * @endcode
     */
    void replaceTrayWithPlayFieldCard(int cardIndex);
    
    // ==================== 查询方法 ====================
    
    /**
     * 获取游戏模型
     * 
     * @return GameModel* 游戏模型指针
     */
    GameModel* getGameModel() const;
    
    /**
     * 获取桌面视图
     * 
     * @return PlayFieldView* 桌面视图指针
     */
    PlayFieldView* getPlayFieldView() const;
    
    /**
     * 设置手牌堆控制器引用
     * 
     * 用于在桌面牌匹配后通知手牌区更新视图
     * 
     * @param stackController 手牌堆控制器指针
     */
    void setStackController(StackController* stackController);
    
    /**
     * 设置游戏控制器引用
     * 
     * 用于通知游戏完成
     * 
     * @param gameController 游戏控制器指针
     */
    void setGameController(class GameController* gameController);
    
private:
    /**
     * 处理游戏胜利
     * 
     * 当桌面牌全部清空时调用
     */
    void handleGameWon();
};

#endif // __PLAYFIELD_CONTROLLER_H__
