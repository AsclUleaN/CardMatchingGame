# Back 按钮退出游戏功能实现

## 实现日期
2024年

## 功能描述
在关卡选择场景（LevelSelectionScene）中，点击"Back"按钮可以退出游戏。

## 实现位置
**文件**: `Classes/controllers/LevelSelectionController.cpp`
**方法**: `handleBackClick()`

## 实现代码

```cpp
void LevelSelectionController::handleBackClick()
{
    CCLOG("LevelSelectionController::handleBackClick() - Handling back button click event");
    
    // Exit the game
    CCLOG("LevelSelectionController::handleBackClick() - Exiting game");
    Director::getInstance()->end();
    
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
    exit(0);
#endif
}
```

## 工作原理

1. **用户点击 Back 按钮**
   - LevelSelectionScene 中的 Back 按钮被点击

2. **触发回调**
   - 按钮的点击事件触发 `onBackButtonClicked()` 方法
   - 该方法调用 `_onBackClickCallback` 回调函数

3. **执行退出逻辑**
   - 回调函数调用 `LevelSelectionController::handleBackClick()`
   - 调用 `Director::getInstance()->end()` 退出游戏
   - 在 iOS 平台上额外调用 `exit(0)` 确保完全退出

## 平台兼容性

- **Windows**: 使用 `Director::getInstance()->end()` 正常退出
- **Android**: 使用 `Director::getInstance()->end()` 正常退出
- **iOS**: 需要额外调用 `exit(0)` 来完全退出应用

## 测试步骤

1. 启动游戏
2. 进入关卡选择场景（主页面）
3. 点击屏幕底部的"Back"按钮
4. 验证游戏是否正常退出

## 注意事项

- `Director::getInstance()->end()` 会触发应用的正常退出流程
- 在退出前，AudioManager 会自动停止所有音乐并释放资源（通过析构函数）
- 所有 Cocos2d-x 资源会被正确清理

## 相关文件

- `Classes/views/LevelSelectionScene.h` - Back 按钮的 UI 定义
- `Classes/views/LevelSelectionScene.cpp` - Back 按钮的创建和事件处理
- `Classes/controllers/LevelSelectionController.h` - 控制器接口定义
- `Classes/controllers/LevelSelectionController.cpp` - 退出逻辑实现

## 修改历史

- 2024年: 实现 Back 按钮退出游戏功能
  - 之前: `handleBackClick()` 方法为空（只有 TODO 注释）
  - 现在: 调用 `Director::getInstance()->end()` 退出游戏
