/**
 * StackController.h
 * 
 * 手牌堆区域控制器类
 * 
 * 职责：
 * - 处理手牌堆区域的用户交互（点击手牌、点击回退按钮）
 * - 验证手牌选择操作的合法性（非顶部牌才可选）
 * - 协调 GameModel 和 StackView 之间的交互
 * - 记录手牌选择操作到 UndoManager
 * - 触发手牌选择动画和回退动画
 * - 管理回退按钮的启用/禁用状态
 * 
 * 使用场景：
 * - 作为 GameController 的成员，处理手牌区域的业务逻辑
 * - 响应 StackView 的点击事件
 * - 与 UndoManager 协作记录和执行回退操作
 * 
 * 业务流程：
 * 1. 用户点击手牌
 * 2. StackView 触发点击回调
 * 3. StackController 验证手牌是否可选（非顶部牌）
 * 4. 如果可选，记录操作到 UndoManager
 * 5. 播放手牌选择动画
 * 6. 动画完成后更新 GameModel
 * 7. 更新 StackView 显示
 * 
 * 手牌选择规则：
 * - 只有非顶部牌才可以被选择
 * - 点击当前顶部牌不执行任何操作（幂等性）
 * - 选择后该牌成为新的顶部牌
 * 
 * 设计原则：
 * - Controller 作为 Model 和 View 之间的唯一通信桥梁
 * - 不持有 View 的所有权，只持有引用
 * - 通过回调函数与 View 通信
 * - 函数不超过50行，保持代码简洁
 */

#ifndef __STACK_CONTROLLER_H__
#define __STACK_CONTROLLER_H__

#include "../models/GameModel.h"
#include "../views/StackView.h"
#include "../managers/UndoManager.h"

// 前向声明
class PlayFieldController;
class DeckView;

/**
 * StackController 类
 * 
 * 处理手牌堆区域的业务逻辑和用户交互
 */
class StackController {
private:
    /**
     * 游戏模型指针
     * 用于查询和修改游戏状态
     * 注意：不拥有 GameModel 的所有权
     */
    GameModel* _gameModel;
    
    /**
     * 手牌堆视图指针
     * 用于更新显示和触发动画
     * 注意：不拥有 StackView 的所有权
     */
    StackView* _stackView;
    
    /**
     * 回退管理器指针
     * 用于记录操作历史和执行回退
     * 注意：不拥有 UndoManager 的所有权
     */
    UndoManager* _undoManager;
    
    /**
     * 桌面牌控制器指针
     * 用于在桌面牌回退时更新桌面视图
     * 注意：不拥有 PlayFieldController 的所有权
     */
    PlayFieldController* _playfieldController;
    
    /**
     * 牌堆视图指针
     * 用于更新牌堆显示和触发翻牌动画
     * 注意：不拥有 DeckView 的所有权
     */
    DeckView* _deckView;

public:
    /**
     * 构造函数
     * 
     * 创建手牌堆控制器并关联游戏模型
     * 
     * @param model 游戏模型指针（不能为 nullptr）
     * @param undoManager 回退管理器指针（不能为 nullptr）
     */
    StackController(GameModel* model, UndoManager* undoManager);
    
    /**
     * 析构函数
     */
    ~StackController();
    
    // 禁止拷贝和赋值
    StackController(const StackController&) = delete;
    StackController& operator=(const StackController&) = delete;
    
    // ==================== 初始化方法 ====================
    
    /**
     * 初始化视图并注册回调
     * 
     * 将 StackView 与 Controller 关联
     * 注册手牌点击回调和回退按钮点击回调
     * 
     * 业务流程：
     * 1. 保存视图指针
     * 2. 注册手牌点击回调，将点击事件转发到 handleCardClick
     * 3. 注册回退按钮点击回调，将点击事件转发到 handleUndoClick
     * 4. 更新回退按钮的启用状态
     * 
     * @param view 手牌堆视图指针（不能为 nullptr）
     * 
     * 使用示例：
     * @code
     * auto stackView = StackView::create(gameModel, resConfig);
     * stackController->initView(stackView);
     * @endcode
     */
    void initView(StackView* view);
    
    /**
     * 初始化牌堆视图并注册回调
     * 
     * 将 DeckView 与 Controller 关联
     * 注册牌堆点击回调
     * 
     * @param view 牌堆视图指针（不能为 nullptr）
     */
    void initDeckView(DeckView* view);
    
    // ==================== 事件处理方法 ====================
    
    /**
     * 处理手牌点击事件
     * 
     * 当用户点击手牌时调用此方法
     * 
     * 业务流程：
     * 1. 验证手牌索引是否有效
     * 2. 检查手牌是否可选（非顶部牌）
     * 3. 如果可选，调用 replaceTopCardWithStackCard 执行手牌替换逻辑
     * 4. 如果不可选（是顶部牌），忽略点击（无操作）
     * 
     * @param cardIndex 被点击的手牌索引
     * 
     * 注意：
     * - 如果索引无效或是顶部牌，此方法不执行任何操作
     * - 可选判断逻辑：index != topCardIndex
     */
    void handleCardClick(int cardIndex);
    
    /**
     * 处理回退按钮点击事件
     * 
     * 当用户点击回退按钮时调用此方法
     * 
     * 业务流程：
     * 1. 检查是否可以回退（操作历史不为空）
     * 2. 从 UndoManager 获取最后一个操作
     * 3. 根据操作类型执行相应的回退动画
     * 4. 动画完成后调用 UndoManager 执行回退逻辑
     * 5. 更新视图显示
     * 6. 更新回退按钮的启用状态
     * 
     * 注意：
     * - 如果操作历史为空，此方法不执行任何操作
     * - 支持连续多次回退
     */
    void handleUndoClick();
    
    /**
     * 处理牌堆点击事件
     * 
     * 当用户点击牌堆时调用此方法
     * 
     * 业务流程：
     * 1. 验证牌堆不为空
     * 2. 调用 replaceThroughFlip 执行翻牌替换逻辑
     * 
     * 注意：
     * - 如果牌堆为空，此方法不执行任何操作
     */
    void handleDeckClick();
    
    // ==================== 业务逻辑方法 ====================
    
    /**
     * 执行手牌替换逻辑
     * 
     * 将指定索引的手牌设置为新的顶部牌，执行完整的手牌选择流程
     * 
     * 业务流程：
     * 1. 获取当前顶部牌和被选中的手牌
     * 2. 创建 HandCardSelectionOperation 操作对象
     * 3. 记录操作到 UndoManager
     * 4. 播放手牌选择动画（手牌移动到顶部牌位置）
     * 5. 动画完成后：
     *    a. 更新顶部牌索引为被选中的手牌索引
     *    b. 更新视图显示
     *    c. 更新回退按钮的启用状态
     * 
     * @param cardIndex 要选择的手牌索引
     * 
     * 注意：
     * - 此方法假设手牌已通过可选验证
     * - 动画期间会禁用用户输入
     * - 动画时长为 200 毫秒
     * 
     * 使用示例：
     * @code
     * if (gameModel->isStackCardSelectable(cardIndex)) {
     *     replaceTopCardWithStackCard(cardIndex);
     * }
     * @endcode
     */
    void replaceTopCardWithStackCard(int cardIndex);
    
    /**
     * 通过翻牌替换顶部牌
     * 
     * 从牌堆翻开最上方的牌并替换当前顶部牌
     * 
     * 业务流程：
     * 1. 获取牌堆顶牌和当前顶牌
     * 2. 保存新的顶牌索引（添加牌之前的手牌数量）
     * 3. 将牌堆顶牌添加到手牌中
     * 4. 创建 FlipOperation 操作对象
     * 5. 播放翻牌和替换动画
     * 6. 动画完成后：
     *    a. 记录操作到 UndoManager
     *    b. 从牌堆移除顶牌
     *    c. 更新顶部牌索引为翻开的牌在手牌中的索引
     *    d. 更新视图显示
     *    e. 更新回退按钮状态
     * 
     * 注意：
     * - 牌堆顶牌在播放动画之前就被添加到手牌中
     * - 新的顶牌索引在添加牌之前就已确定
     * - 动画期间会禁用所有用户交互
     */
    void replaceThroughFlip();
    
    // ==================== 查询方法 ====================
    
    /**
     * 获取游戏模型
     * 
     * @return GameModel* 游戏模型指针
     */
    GameModel* getGameModel() const;
    
    /**
     * 获取手牌堆视图
     * 
     * @return StackView* 手牌堆视图指针
     */
    StackView* getStackView() const;
    
    /**
     * 更新回退按钮状态
     * 
     * 根据 UndoManager 的状态更新回退按钮的启用/禁用状态
     * 
     * 使用场景：
     * - 在记录操作后调用（启用回退按钮）
     * - 在执行回退后调用（可能禁用回退按钮）
     * - 在初始化视图时调用
     */
    void updateUndoButtonState();
    
    /**
     * 设置桌面牌控制器引用
     * 
     * 用于在桌面牌回退时更新桌面视图
     * 
     * @param playfieldController 桌面牌控制器指针
     */
    void setPlayFieldController(PlayFieldController* playfieldController);

private:
    /**
     * 执行手牌选择操作的回退动画
     * 
     * 将当前顶部牌移动回原来的手牌位置
     * 
     * @param operation 手牌选择操作对象
     * @param callback 动画完成时的回调函数
     */
    void playHandCardSelectionUndoAnimation(HandCardSelectionOperation* operation, const std::function<void()>& callback);
    
    /**
     * 执行桌面牌匹配操作的回退动画
     * 
     * 将匹配的牌从手牌区移动回桌面原位置
     * 
     * @param operation 桌面牌匹配操作对象
     * @param callback 动画完成时的回调函数
     */
    void playTableCardMatchUndoAnimation(TableCardMatchOperation* operation, const std::function<void()>& callback);
    
    /**
     * 执行翻牌操作的回退动画
     * 
     * 将当前顶牌移回牌堆位置并翻转到背面
     * 
     * @param operation 翻牌操作对象
     * @param callback 动画完成时的回调函数
     */
    void playFlipUndoAnimation(FlipOperation* operation, const std::function<void()>& callback);
};

#endif // __STACK_CONTROLLER_H__
