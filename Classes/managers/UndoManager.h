/**
 * UndoManager.h
 * 
 * 回退管理器类
 * 
 * 职责：
 * - 管理操作历史栈，记录所有可回退的操作
 * - 执行回退操作，恢复游戏状态到操作前
 * - 通过回调接口通知 Controller 执行回退动画
 * - 提供操作历史的查询接口
 * 
 * 使用场景：
 * - 作为 GameController 的成员变量（禁止单例模式）
 * - 在用户执行操作时记录操作历史
 * - 在用户点击回退按钮时执行回退
 * 
 * 操作历史管理逻辑：
 * - 使用 std::vector 作为操作历史栈
 * - 新操作添加到栈顶（vector 末尾）
 * - 回退时从栈顶取出操作并执行逆向逻辑
 * - 回退后从历史栈中移除该操作
 * 
 * 内存管理：
 * - 使用原始指针管理 IOperation 对象
 * - UndoManager 负责 IOperation 对象的生命周期
 * - 在析构函数和 clear() 方法中释放所有操作对象
 * 
 * 注意事项：
 * - 禁止使用单例模式，必须作为 GameController 的成员
 * - 禁止反向依赖 Controller
 * - 通过回调接口与 Controller 通信
 */

#ifndef __UNDO_MANAGER_H__
#define __UNDO_MANAGER_H__

#include "../models/GameModel.h"
#include "../models/UndoModel.h"
#include <vector>
#include <functional>

/**
 * UndoManager 类
 * 
 * 管理游戏操作的回退功能
 * 维护操作历史栈，支持连续多次回退
 */
class UndoManager {
private:
    /**
     * 操作历史栈
     * 存储所有可回退的操作
     * 栈顶（vector 末尾）是最近的操作
     */
    std::vector<IOperation*> _operationHistory;
    
    /**
     * 游戏模型引用
     * 用于在回退时修改游戏状态
     * 注意：不拥有 GameModel 的所有权
     */
    GameModel* _gameModel;

public:
    /**
     * 构造函数
     * 
     * 创建回退管理器并关联游戏模型
     * 
     * @param gameModel 游戏模型指针（不能为 nullptr）
     */
    explicit UndoManager(GameModel* gameModel);
    
    /**
     * 析构函数
     * 
     * 释放所有操作历史对象的内存
     */
    ~UndoManager();
    
    // 禁止拷贝和赋值
    UndoManager(const UndoManager&) = delete;
    UndoManager& operator=(const UndoManager&) = delete;
    
    // ==================== 操作记录方法 ====================
    
    /**
     * 记录操作
     * 
     * 将操作添加到历史栈顶
     * UndoManager 接管操作对象的所有权
     * 
     * 使用场景：
     * - 在 Controller 执行手牌选择操作后调用
     * - 在 Controller 执行桌面牌匹配操作后调用
     * 
     * @param operation 操作对象指针（不能为 nullptr）
     *                  调用后 UndoManager 拥有该对象的所有权
     */
    void recordOperation(IOperation* operation);
    
    // ==================== 回退方法 ====================
    
    /**
     * 执行回退
     * 
     * 从历史栈顶取出最近的操作，执行逆向逻辑，恢复游戏状态
     * 
     * 回退流程：
     * 1. 检查历史栈是否为空
     * 2. 从栈顶取出操作对象
     * 3. 根据操作类型执行相应的逆向逻辑：
     *    - HandCardSelectionOperation: 恢复顶部牌索引
     *    - TableCardMatchOperation: 将匹配的牌放回桌面，移除手牌，恢复顶部牌
     * 4. 从历史栈中移除该操作
     * 5. 释放操作对象内存
     * 
     * 注意：
     * - 如果历史栈为空，此方法不执行任何操作
     * - 回退后操作对象会被销毁，无法再次回退同一操作
     * 
     * @return 操作对象指针（调用者负责释放内存），如果历史栈为空则返回 nullptr
     */
    IOperation* undo();
    
    /**
     * 判断是否可以回退
     * 
     * @return true 如果操作历史栈不为空，false 否则
     */
    bool canUndo() const;
    
    // ==================== 查询方法 ====================
    
    /**
     * 获取操作历史栈的引用
     * 
     * 用于调试和显示操作历史
     * 
     * @return 操作历史栈的 const 引用
     */
    const std::vector<IOperation*>& getOperationHistory() const;
    
    /**
     * 获取最后一个操作
     * 
     * 返回栈顶操作但不移除
     * 
     * @return 最后一个操作的指针，如果历史栈为空则返回 nullptr
     */
    IOperation* getLastOperation() const;
    
    /**
     * 获取操作历史数量
     * 
     * @return 历史栈中的操作数量
     */
    size_t getOperationCount() const;
    
    // ==================== 清空方法 ====================
    
    /**
     * 清空操作历史
     * 
     * 释放所有操作对象的内存并清空历史栈
     * 
     * 使用场景：
     * - 重新开始游戏时
     * - 加载新关卡时
     */
    void clear();

private:
    /**
     * 执行手牌选择操作的回退
     * 
     * 逆向逻辑：
     * - 将顶部牌索引恢复为操作前的索引
     * 
     * @param operation 手牌选择操作对象
     */
    void undoHandCardSelection(HandCardSelectionOperation* operation);
    
    /**
     * 执行桌面牌匹配操作的回退
     * 
     * 逆向逻辑：
     * - 将匹配的牌从手牌堆末尾移除
     * - 将匹配的牌放回桌面的原位置
     * - 恢复之前的顶部牌索引
     * 
     * @param operation 桌面牌匹配操作对象
     */
    void undoTableCardMatch(TableCardMatchOperation* operation);
};

#endif // __UNDO_MANAGER_H__
