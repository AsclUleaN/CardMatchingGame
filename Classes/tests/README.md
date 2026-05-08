# 核心功能测试

本目录包含纸牌匹配游戏的核心功能测试。

## 测试文件

### CoreFunctionalityTest.cpp
测试游戏的三个核心功能：

#### 任务 20.1: 测试手牌区翻牌功能
- **test_HandCardSelection_Basic**: 基本手牌选择功能
  - 验证点击手牌区的牌后顶部牌索引更新
  - 验证手牌数量保持不变
  - 验证操作被记录到历史中

- **test_HandCardSelection_TopCardNotSelectable**: 顶部牌不可选择（幂等性）
  - 验证当前顶部牌不可选择
  - 验证其他手牌可选择

- **test_HandCardSelection_CardCountInvariance**: 手牌数量守恒
  - 验证多次手牌选择后手牌数量保持不变

- **test_HandCardSelection_TopCardReplacement**: 顶部牌被正确替换
  - 验证选择手牌后新的顶部牌是被选中的牌

#### 任务 20.2: 测试桌面牌匹配功能
- **test_TableCardMatch_MatchableCard**: 可匹配的桌面牌
  - 验证点数差为1的桌面牌可以匹配
  - 验证匹配后桌面牌数量减少1
  - 验证匹配后手牌数量增加1
  - 验证匹配的牌成为新的顶部牌

- **test_TableCardMatch_NonMatchableCard**: 不可匹配的桌面牌（点击无反应）
  - 验证点数差不为1的桌面牌不可匹配

- **test_TableCardMatch_IgnoreSuit**: 匹配判断忽略花色
  - 验证所有花色的牌只要点数差为1都可匹配

- **test_TableCardMatch_MonotonicDecrease**: 桌面牌数量单调递减
  - 验证每次成功匹配后桌面牌数量严格减少1

#### 任务 20.3: 测试回退功能
- **test_Undo_HandCardSelection**: 回退手牌选择操作
  - 验证回退后顶部牌索引恢复
  - 验证回退后操作历史为空

- **test_Undo_TableCardMatch**: 回退桌面牌匹配操作
  - 验证回退后桌面牌数量恢复
  - 验证回退后手牌数量恢复
  - 验证回退后顶部牌恢复

- **test_Undo_MultipleOperations**: 连续多次回退
  - 验证多个操作按逆序回退
  - 验证所有回退完成后状态完全恢复

- **test_Undo_EmptyHistory**: 操作历史为空时回退按钮禁用
  - 验证初始状态操作历史为空
  - 验证操作历史为空时回退返回nullptr

- **test_Undo_Idempotence**: 操作历史为空时多次回退的幂等性
  - 验证操作历史为空时多次回退状态不变

- **test_Undo_RoundTrip**: 操作后立即回退的往返属性
  - 验证执行操作后立即回退，状态完全恢复

## 编译和运行

### 前提条件
- 已安装 Cocos2d-x 3.17
- 已配置 C++ 编译环境（g++ 或 clang++）

### 编译命令示例

#### Linux/Mac
```bash
# 编译 CoreFunctionalityTest
g++ -std=c++11 \
    Classes/tests/CoreFunctionalityTest.cpp \
    Classes/models/CardModel.cpp \
    Classes/models/GameModel.cpp \
    Classes/models/UndoModel.cpp \
    Classes/managers/UndoManager.cpp \
    -I/path/to/cocos2d-x/cocos \
    -I/path/to/cocos2d-x/cocos/platform \
    -I/path/to/cocos2d-x/external \
    -L/path/to/cocos2d-x/build/lib \
    -lcocos2d \
    -o test_core_functionality

# 运行测试
./test_core_functionality
```

#### Windows (使用 Visual Studio)
1. 打开 Visual Studio
2. 创建新的控制台应用程序项目
3. 添加以下文件到项目：
   - `Classes/tests/CoreFunctionalityTest.cpp`
   - `Classes/models/CardModel.cpp`
   - `Classes/models/GameModel.cpp`
   - `Classes/models/UndoModel.cpp`
   - `Classes/managers/UndoManager.cpp`
4. 配置项目包含目录：
   - Cocos2d-x 头文件目录
   - Cocos2d-x 平台头文件目录
5. 配置项目库目录和链接库
6. 编译并运行

### 简化编译（如果已有 Cocos2d-x 项目）
如果您已经有一个 Cocos2d-x 项目，可以将测试文件添加到项目中：

1. 将 `CoreFunctionalityTest.cpp` 添加到项目
2. 修改 `AppDelegate.cpp` 中的 `applicationDidFinishLaunching()` 方法，临时调用测试：
   ```cpp
   // 临时添加测试代码
   extern int main();
   main();
   return true;
   ```
3. 编译并运行项目

## 测试输出示例

```
========================================
   核心功能测试
   任务 20: 测试核心功能
========================================

========================================
   任务 20.1: 测试手牌区翻牌功能
========================================

=== 测试 20.1.1: 基本手牌选择功能 ===
[PASS] 初始顶部牌索引应该是 0 (expected: 0, actual: 0)
[PASS] 选择后顶部牌索引应该是 2 (expected: 2, actual: 2)
[PASS] 手牌数量应该保持不变 (expected: 5, actual: 5)
[PASS] 操作应该被记录到历史中

...

========================================
   所有测试完成
========================================
```

## 注意事项

1. **依赖关系**: 测试依赖于以下类的实现：
   - `CardModel`
   - `GameModel`
   - `UndoModel` (包括 `HandCardSelectionOperation` 和 `TableCardMatchOperation`)
   - `UndoManager`

2. **Cocos2d-x 依赖**: 测试使用了 `cocos2d::Vec2` 类型，需要链接 Cocos2d-x 库。

3. **测试独立性**: 每个测试函数都创建独立的 `GameModel` 和 `UndoManager` 实例，确保测试之间互不影响。

4. **内存管理**: 测试中使用 `new` 创建的对象都在测试结束时使用 `delete` 释放，避免内存泄漏。

## 扩展测试

如果需要添加更多测试，可以参考现有测试的结构：

```cpp
void test_YourNewTest() {
    std::cout << "\n=== 测试描述 ===" << std::endl;
    
    // 1. 创建测试数据
    GameModel* model = createTestGameModel();
    
    // 2. 执行操作
    // ...
    
    // 3. 验证结果
    assertTrue(condition, "验证消息");
    assertEqual(expected, actual, "验证消息");
    
    // 4. 清理资源
    delete model;
}
```

然后在 `main()` 函数中调用新的测试函数。

## 测试覆盖率

当前测试覆盖了以下需求：

- ✅ 需求 1: 手牌区卡牌选择
  - 验收标准 1.1-1.6 全部覆盖

- ✅ 需求 2: 桌面牌匹配规则
  - 验收标准 2.1-2.9 全部覆盖

- ✅ 需求 3: 回退功能
  - 验收标准 3.1-3.8 全部覆盖

- ✅ 正确性属性
  - 属性 1: 匹配规则不变性
  - 属性 2: 回退操作逆向性
  - 属性 3: 操作历史幂等性
  - 属性 4: 卡牌总数守恒
  - 属性 5: 匹配操作单调性

## 故障排除

### 编译错误
- 确保 Cocos2d-x 头文件路径正确
- 确保所有依赖的 .cpp 文件都被编译
- 检查 C++ 标准版本（需要 C++11 或更高）

### 链接错误
- 确保 Cocos2d-x 库路径正确
- 确保链接了 `libcocos2d` 库

### 运行时错误
- 检查是否有内存泄漏（使用 valgrind 或类似工具）
- 检查是否有空指针访问
- 查看控制台输出的错误信息
