/**
 * LevelSelectionScene.h
 * 
 * 关卡选择场景视图类
 * 
 * 职责：
 * - 显示3个关卡按钮
 * - 显示关卡状态（完成标记、锁定图标）
 * - 显示关卡难度标识
 * - 通过回调通知controller用户操作
 * 
 * 使用场景：
 * - 由 LevelSelectionController 创建和管理
 * - 作为关卡选择的主视图
 * 
 * UI布局（1080x2080）：
 * - 标题位于顶部
 * - 3个关卡按钮垂直排列在中间
 * - 返回按钮位于底部
 */

#ifndef __LEVEL_SELECTION_SCENE_H__
#define __LEVEL_SELECTION_SCENE_H__

#include "cocos2d.h"
#include "ui/CocosGUI.h"
#include <functional>

// 前向声明
class AudioManager;

/**
 * LevelSelectionScene 类
 * 
 * 关卡选择场景
 * 继承自 cocos2d::Scene
 */
class LevelSelectionScene : public cocos2d::Scene {
private:
    /**
     * 背景精灵（卡通风景画）
     */
    cocos2d::Sprite* _backgroundSprite;
    
    /**
     * 关卡按钮数组（3个关卡）
     */
    cocos2d::ui::Button* _levelButtons[3];
    
    /**
     * 关卡标签数组（显示关卡编号和难度）
     */
    cocos2d::Label* _levelLabels[3];
    
    /**
     * 关卡状态标签数组（显示完成/解锁/锁定状态）
     */
    cocos2d::Label* _statusLabels[3];
    
    /**
     * 标题标签
     */
    cocos2d::Label* _titleLabel;
    
    /**
     * 返回按钮
     */
    cocos2d::ui::Button* _backButton;
    
    /**
     * 音频管理器指针
     * 用于播放背景音乐
     * 注意：不拥有 AudioManager 的所有权
     */
    AudioManager* _audioManager;
    
    /**
     * 关卡点击回调函数
     * 参数：关卡编号（1-3）
     */
    std::function<void(int)> _onLevelClickCallback;
    
    /**
     * 返回按钮点击回调函数
     */
    std::function<void()> _onBackClickCallback;

public:
    /**
     * 创建 LevelSelectionScene 实例
     * 
     * @return LevelSelectionScene* 创建的场景实例，如果创建失败返回 nullptr
     */
    static LevelSelectionScene* create();
    
    /**
     * 初始化 LevelSelectionScene
     * 
     * 创建UI元素并布局
     * 
     * @return true 表示初始化成功，false 表示失败
     */
    virtual bool init();
    
    /**
     * 场景进入时调用
     * 
     * 播放关卡选择场景的背景音乐
     */
    virtual void onEnter() override;
    
    // ==================== 回调设置方法 ====================
    
    /**
     * 设置关卡点击回调函数
     * 
     * @param callback 回调函数，参数为关卡编号（1-3）
     */
    void setOnLevelClickCallback(const std::function<void(int)>& callback);
    
    /**
     * 设置返回按钮点击回调函数
     * 
     * @param callback 回调函数
     */
    void setOnBackClickCallback(const std::function<void()>& callback);
    
    // ==================== 视图更新方法 ====================
    
    /**
     * 更新关卡按钮状态
     * 
     * @param levelId 关卡编号（1-3）
     * @param isCompleted 是否已完成
     * @param isUnlocked 是否已解锁
     * @param difficulty 关卡难度（"easy", "medium", "hard"）
     */
    void updateLevelButton(int levelId, bool isCompleted, bool isUnlocked, const std::string& difficulty);
    
    /**
     * 刷新所有按钮
     * 
     * 由 controller 调用，用于更新所有关卡按钮的状态
     */
    void refreshAllButtons();
    
    // ==================== AudioManager 设置方法 ====================
    
    /**
     * 设置音频管理器
     * 
     * @param audioManager 音频管理器指针
     */
    void setAudioManager(AudioManager* audioManager);

private:
    /**
     * 创建背景
     * 
     * 创建卡通风景画风格的背景（天空+草地）
     */
    void createBackground();
    
    /**
     * 创建UI元素
     * 
     * 创建标题、关卡按钮、返回按钮
     */
    void createUI();
    
    /**
     * 布局按钮
     * 
     * 设置所有UI元素的位置
     */
    void layoutButtons();
    
    /**
     * 关卡按钮点击事件处理
     * 
     * @param levelId 关卡编号（1-3）
     */
    void onLevelButtonClicked(int levelId);
    
    /**
     * 返回按钮点击事件处理
     */
    void onBackButtonClicked();
    
    /**
     * 获取难度显示文本
     * 
     * @param difficulty 难度字符串（"easy", "medium", "hard"）
     * @return 难度显示文本（"简单", "中等", "困难"）
     */
    std::string getDifficultyText(const std::string& difficulty) const;
    
    /**
     * 获取难度颜色
     * 
     * @param difficulty 难度字符串（"easy", "medium", "hard"）
     * @return 难度对应的颜色
     */
    cocos2d::Color3B getDifficultyColor(const std::string& difficulty) const;
};

#endif // __LEVEL_SELECTION_SCENE_H__
