# 卡牌匹配游戏 (Card Matching Game)

一个基于 Cocos2d-x 3.17 开发的纸牌匹配消除游戏，采用 MVC 架构设计，具有良好的可维护性和可扩展性。

![Game Screenshot](docs/screenshot.png)

## 📋 项目概述

### 游戏玩法
- **目标**: 按照顺序匹配消除所有桌面上的纸牌
- **规则**: 点击的牌必须比手牌区顶牌的点数大1或小1（无花色限制）
- **特色**: 
  - 支持回退操作
  - 多关卡系统
  - 进度自动保存
  - 牌堆翻牌机制

### 技术特点
- ✅ **MVC 架构**: 清晰的分层设计，职责分离
- ✅ **可扩展性**: 易于添加新卡牌类型和新功能
- ✅ **可维护性**: 代码规范，注释完整
- ✅ **性能优化**: 对象池、资源复用
- ✅ **跨平台**: 支持 Windows/iOS/Android

## 🚀 快速开始

### 环境要求
- **操作系统**: Windows 10/11
- **开发工具**: Visual Studio 2019/2022
- **引擎版本**: Cocos2d-x 3.17
- **编译器**: MSVC (C++11)

### 编译运行

#### Windows 平台
```bash
# 1. 克隆项目
git clone https://github.com/yourusername/CardMatchingGame.git
cd CardMatchingGame

# 2. 打开 Visual Studio 项目
# 双击打开 proj.win32/CardMatchingGame.sln

# 3. 编译运行
# 在 Visual Studio 中按 F5 或点击"本地 Windows 调试器"
```

#### 配置说明
- **分辨率**: 1080 x 2080
- **窗口缩放**: 0.5 (实际显示 540 x 1040)
- **设计分辨率策略**: FIXED_WIDTH

### 项目结构
```
CardMatchingGame/
├── Classes/                    # C++ 源代码
│   ├── configs/                # 配置相关（关卡、资源）
│   ├── models/                 # 数据模型（CardModel, GameModel）
│   ├── views/                  # 视图层（CardView, GameView）
│   ├── controllers/            # 控制器（GameController）
│   ├── managers/               # 管理器（UndoManager, LevelProgressManager）
│   ├── services/               # 服务层（GameModelGenerator）
│   └── utils/                  # 工具类（AnimationUtils, GeometryUtils）
├── Resources/                  # 资源文件
│   ├── res_extracted/res/      # 卡牌图片资源
│   ├── configs/                # 关卡配置 JSON
│   ├── audio/                  # 音频文件
│   └── backgrounds/            # 背景图片
├── cocos2d/                    # Cocos2d-x 引擎
├── proj.win32/                 # Windows 项目文件
├── DESIGN_DOCUMENT.md          # 程序设计文档
└── README.md                   # 本文件
```

## 🎮 核心功能

### 1. 卡牌匹配系统
- 动态组合渲染卡牌（背景 + 数字 + 花色）
- 匹配规则：点数差值为 ±1
- 支持 52 张标准扑克牌

### 2. 回退系统
- 快照模式实现
- 支持多步回退
- 可配置回退次数限制

### 3. 关卡系统
- JSON 配置关卡数据
- 关卡进度持久化
- 关卡解锁机制

### 4. 音频系统
- 背景音乐播放
- 生命周期管理（暂停/恢复）
- 音量控制

## 📖 文档

### 核心文档
- [程序设计文档](DESIGN_DOCUMENT.md) - 详细的架构设计和扩展指南
- [API 文档](docs/API.md) - 类和方法的详细说明
- [关卡配置指南](docs/LEVEL_CONFIG.md) - 如何创建新关卡

### 扩展指南
详见 [DESIGN_DOCUMENT.md](DESIGN_DOCUMENT.md) 中的"扩展指南"章节：
- 如何添加新卡牌类型
- 如何扩展回退功能
- 如何添加新关卡

## 🏗️ 架构设计

### MVC 分层架构
```
┌─────────────────────────────────────────┐
│           Application Layer              │
│            (AppDelegate)                 │
└──────────────┬──────────────────────────┘
               │
    ┌──────────┴──────────┐
    │                     │
┌───▼────────┐    ┌───────▼────────┐
│ Controller │◄───┤     Model      │
│   Layer    │    │     Layer      │
└───┬────────┘    └────────────────┘
    │
    │ 更新
    ▼
┌────────────┐
│    View    │
│   Layer    │
└────────────┘
```

### 核心类关系
- **GameController**: 游戏主控制器，协调各子系统
- **GameModel**: 游戏状态数据（桌面牌、手牌、牌堆）
- **CardModel**: 单张卡牌数据（花色、点数、状态）
- **UndoManager**: 回退操作管理
- **LevelProgressManager**: 关卡进度管理

详细架构图请参考 [DESIGN_DOCUMENT.md](DESIGN_DOCUMENT.md)

## 🧪 测试

### 运行测试
```bash
# 编译测试项目
cd Classes/tests
mkdir build && cd build
cmake ..
make

# 运行测试
./CardMatchingGameTests
```

### 测试覆盖
- ✅ CardModel 匹配逻辑测试
- ✅ UndoManager 回退功能测试
- ✅ GameModel 状态管理测试
- ⏳ 集成测试（开发中）

## 📝 编码规范

### 命名规范
- **类名**: `PascalCase` (例如: `CardModel`)
- **成员变量**: `_camelCase` (例如: `_cardModel`)
- **方法名**: `camelCase` (例如: `tryMatchCard`)
- **常量**: `kPascalCase` (例如: `kMaxUndoSteps`)

### 代码质量要求
- 每个类最多 500 行代码
- 每个方法最多 50 行代码
- 所有公共方法必须有注释
- 遵循单一职责原则

详细规范请参考 [DESIGN_DOCUMENT.md](DESIGN_DOCUMENT.md)

## 🔧 常见问题

### Q: 如何添加新关卡？
A: 在 `Resources/configs/` 目录下创建新的 JSON 文件，参考 `level_1.json` 的格式。

### Q: 如何修改卡牌样式？
A: 替换 `Resources/res_extracted/res/` 目录下的图片资源即可。

### Q: 如何调整回退次数？
A: 修改 `UndoManager` 的 `_maxUndoSteps` 参数。

### Q: 编译错误怎么办？
A: 确保 Cocos2d-x 3.17 正确安装，检查项目属性中的包含目录和库目录配置。

## 🤝 贡献指南

欢迎提交 Issue 和 Pull Request！

### 提交规范
- `feat`: 新功能
- `fix`: Bug 修复
- `docs`: 文档更新
- `refactor`: 代码重构
- `test`: 测试相关

### 开发流程
1. Fork 本仓库
2. 创建特性分支 (`git checkout -b feature/AmazingFeature`)
3. 提交更改 (`git commit -m 'feat: Add some AmazingFeature'`)
4. 推送到分支 (`git push origin feature/AmazingFeature`)
5. 开启 Pull Request

## 📄 许可证

本项目采用 MIT 许可证 - 详见 [LICENSE](LICENSE) 文件

## 👥 作者

- **开发者**: Your Name
- **邮箱**: your.email@example.com
- **GitHub**: [@yourusername](https://github.com/yourusername)

## 🙏 致谢

- Cocos2d-x 团队提供的优秀游戏引擎
- 所有贡献者的支持和帮助

## 📊 项目状态

- ✅ 核心游戏功能完成
- ✅ 关卡系统完成
- ✅ 音频系统完成
- ⏳ 单元测试开发中
- ⏳ 性能优化进行中

---

**最后更新**: 2026-05-08  
**版本**: v1.3.0
