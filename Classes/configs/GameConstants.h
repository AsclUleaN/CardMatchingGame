/**
 * GameConstants.h
 * 
 * 游戏常量定义
 * 
 * 职责：
 * - 定义游戏中使用的所有常量
 * - 避免魔法数字，提高代码可读性
 * - 集中管理配置，便于调整和维护
 * 
 * 使用场景：
 * - 所有需要使用固定数值的地方
 * - 替代硬编码的数字和字符串
 */

#ifndef __GAME_CONSTANTS_H__
#define __GAME_CONSTANTS_H__

namespace GameConstants {
    
    // ==================== 屏幕和分辨率 ====================
    
    /**
     * 设计分辨率宽度
     */
    const float kDesignWidth = 1080.0f;
    
    /**
     * 设计分辨率高度
     */
    const float kDesignHeight = 2080.0f;
    
    /**
     * 窗口缩放比例
     */
    const float kWindowScale = 0.5f;
    
    // ==================== 游戏区域尺寸 ====================
    
    /**
     * 主牌区（PlayField）高度
     */
    const float kPlayFieldHeight = 1500.0f;
    
    /**
     * 手牌区（Stack）高度
     */
    const float kStackHeight = 580.0f;
    
    /**
     * 主牌区起始 Y 坐标
     */
    const float kPlayFieldStartY = kStackHeight;
    
    /**
     * 主牌区结束 Y 坐标
     */
    const float kPlayFieldEndY = kStackHeight + kPlayFieldHeight;
    
    // ==================== 卡牌尺寸 ====================
    
    /**
     * 卡牌宽度（原始尺寸）
     */
    const float kCardWidth = 80.0f;
    
    /**
     * 卡牌高度（原始尺寸）
     */
    const float kCardHeight = 120.0f;
    
    /**
     * 卡牌宽度（放大后）
     */
    const float kCardWidthLarge = 120.0f;
    
    /**
     * 卡牌高度（放大后）
     */
    const float kCardHeightLarge = 180.0f;
    
    /**
     * 卡牌缩放比例
     */
    const float kCardScale = 1.5f;  // 120/80 = 1.5
    
    // ==================== 动画时间 ====================
    
    /**
     * 卡牌移动动画时长（秒）
     */
    const float kCardMoveDuration = 0.3f;
    
    /**
     * 卡牌翻转动画时长（秒）
     */
    const float kCardFlipDuration = 0.2f;
    
    /**
     * 卡牌消失动画时长（秒）
     */
    const float kCardFadeOutDuration = 0.3f;
    
    /**
     * 卡牌出现动画时长（秒）
     */
    const float kCardFadeInDuration = 0.3f;
    
    /**
     * 卡牌缩放动画时长（秒）
     */
    const float kCardScaleDuration = 0.2f;
    
    // ==================== 手牌区布局 ====================
    
    /**
     * 手牌区顶牌 X 坐标
     */
    const float kStackTopCardX = 540.0f;  // 屏幕中心
    
    /**
     * 手牌区顶牌 Y 坐标
     */
    const float kStackTopCardY = 290.0f;
    
    /**
     * 牌堆 X 坐标
     */
    const float kDeckX = 200.0f;
    
    /**
     * 牌堆 Y 坐标
     */
    const float kDeckY = 290.0f;
    
    /**
     * 回退按钮 X 坐标
     */
    const float kUndoButtonX = 880.0f;
    
    /**
     * 回退按钮 Y 坐标
     */
    const float kUndoButtonY = 290.0f;
    
    /**
     * 牌堆卡牌偏移量（用于显示堆叠效果）
     */
    const float kDeckCardOffset = 2.0f;
    
    /**
     * 牌堆最大显示卡牌数量
     */
    const int kDeckMaxVisibleCards = 3;
    
    // ==================== 回退系统 ====================
    
    /**
     * 默认最大回退步数
     */
    const int kDefaultMaxUndoSteps = 10;
    
    /**
     * 简单关卡最大回退步数
     */
    const int kEasyLevelMaxUndoSteps = 15;
    
    /**
     * 中等关卡最大回退步数
     */
    const int kMediumLevelMaxUndoSteps = 10;
    
    /**
     * 困难关卡最大回退步数
     */
    const int kHardLevelMaxUndoSteps = 5;
    
    // ==================== 关卡系统 ====================
    
    /**
     * 总关卡数量
     */
    const int kTotalLevels = 3;
    
    /**
     * 默认解锁关卡（第一关）
     */
    const int kDefaultUnlockedLevel = 1;
    
    /**
     * 关卡配置文件路径前缀
     */
    const char* const kLevelConfigPathPrefix = "configs/level_";
    
    /**
     * 关卡配置文件路径后缀
     */
    const char* const kLevelConfigPathSuffix = ".json";
    
    /**
     * 进度保存文件路径
     */
    const char* const kProgressSaveFilePath = "save/progress.json";
    
    // ==================== 音频系统 ====================
    
    /**
     * 关卡选择场景背景音乐
     */
    const char* const kLevelSelectionMusic = "audio/level_selection.mp3";
    
    /**
     * 游戏场景背景音乐
     */
    const char* const kGameBackgroundMusic = "audio/game_background.mp3";
    
    /**
     * 默认音乐音量
     */
    const float kDefaultMusicVolume = 0.5f;
    
    /**
     * 默认音效音量
     */
    const float kDefaultSoundVolume = 0.7f;
    
    // ==================== 卡牌资源路径 ====================
    
    /**
     * 卡牌背景图片路径
     */
    const char* const kCardBackgroundPath = "res_extracted/res/card_general.png";
    
    /**
     * 卡牌背面图片路径
     */
    const char* const kCardBackPath = "res_extracted/res/card_back.png";
    
    /**
     * 大数字图片路径前缀
     */
    const char* const kBigNumberPathPrefix = "res_extracted/res/number/big_";
    
    /**
     * 花色图片路径前缀
     */
    const char* const kSuitPathPrefix = "res_extracted/res/suits/";
    
    /**
     * 图片路径后缀
     */
    const char* const kImagePathSuffix = ".png";
    
    // ==================== 背景资源 ====================
    
    /**
     * 关卡选择场景背景图片
     */
    const char* const kLevelSelectionBackground = "background_1_00.png";
    
    /**
     * 游戏场景背景图片
     */
    const char* const kGameBackground = "background_1_00.png";
    
    // ==================== UI 常量 ====================
    
    /**
     * 按钮默认宽度
     */
    const float kButtonWidth = 300.0f;
    
    /**
     * 按钮默认高度
     */
    const float kButtonHeight = 100.0f;
    
    /**
     * 标题字体大小
     */
    const float kTitleFontSize = 60.0f;
    
    /**
     * 普通文本字体大小
     */
    const float kNormalFontSize = 40.0f;
    
    /**
     * 小文本字体大小
     */
    const float kSmallFontSize = 30.0f;
    
    // ==================== 颜色常量 ====================
    
    /**
     * 红色卡牌颜色（红桃、方块）
     */
    const char* const kRedCardColor = "red";
    
    /**
     * 黑色卡牌颜色（黑桃、梅花）
     */
    const char* const kBlackCardColor = "black";
    
    // ==================== 调试选项 ====================
    
    /**
     * 是否启用调试日志
     */
    const bool kEnableDebugLog = true;
    
    /**
     * 是否显示 FPS
     */
    const bool kShowFPS = true;
    
    /**
     * 是否启用触摸区域显示
     */
    const bool kShowTouchArea = false;
    
    // ==================== 性能优化 ====================
    
    /**
     * 对象池初始大小
     */
    const int kObjectPoolInitialSize = 52;  // 一副扑克牌的数量
    
    /**
     * 对象池最大大小
     */
    const int kObjectPoolMaxSize = 104;  // 两副扑克牌的数量
    
    /**
     * 是否启用对象池
     */
    const bool kEnableObjectPool = false;  // 暂未实现
    
} // namespace GameConstants

#endif // __GAME_CONSTANTS_H__
