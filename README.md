# 飞机大战 PlaneBattle

基于 **Qt 6（Widgets + Multimedia）与 C++17** 的桌面飞机射击游戏，包含单人闯关、双人合作、双人对战三种模式，以及 Boss 战、道具系统与本地最高分记录。图片与音效通过 Qt 资源系统（`res.qrc`）编译进可执行文件。

<p align="left">
  <a href="https://github.com/lixiaoshuai-git/PlaneBattle/actions/workflows/build.yml"><img src="https://github.com/lixiaoshuai-git/PlaneBattle/actions/workflows/build.yml/badge.svg" alt="build"></a>
  <a href="LICENSE"><img src="https://img.shields.io/github/license/lixiaoshuai-git/PlaneBattle" alt="license"></a>
</p>

## 截图

| 主菜单（当前代码实机运行） | 战斗画面 |
|:---:|:---:|
| ![主菜单](docs/screenshots/menu.png) | ![战斗画面](docs/screenshots/gameplay.png) |

---

## 下载即玩（免编译）

前往 [Releases](https://github.com/lixiaoshuai-git/PlaneBattle/releases/tag/v1.0.0) 下载：

- **`PlaneBattle-v1.0.0-win64.zip`**（约 47 MB）：已用 `windeployqt` 打包全部 Qt / MinGW 运行库与多媒体插件的免安装版本。**解压后双击文件夹内的 `PlaneBattle.exe` 即可运行**，无需本机安装 Qt。
- **`res.zip`**（约 20 MB）：从源码编译所需的图片与音效资源包（供下方“源码构建”使用）。

---

## 玩法与操作

### 游戏模式

| 模式 | 说明 |
|---|---|
| **单人模式** | 击败不断出现的敌机与关卡 Boss，挑战更高分数，本地保存最高分 |
| **双人合作** | 两名玩家共享屏幕协作抗敌，各自独立计算生命值与得分 |
| **双人对战** | 两名玩家互相攻击，同时应对中立敌机，击败对方获胜 |

### 按键说明（与代码一一对应）

- **单人模式**
  | 按键 | 功能 |
  |:---|:---|
  | `W` `A` `S` `D` | 上下左右移动 |
  | `E` | 发射子弹 |
  | `Q` | 使用全屏炸弹（需剩余炸弹数 > 0） |
  | `Esc` | 暂停游戏（可调出“继续游戏 / 返回菜单”按钮） |

- **双人合作**：玩家 1 与单人模式相同（`WASD` 移动、`E` 射击、`Q` 炸弹）；玩家 2 按键如下：

  | 玩家 2 按键 | 功能 |
  |:---|:---|
  | 方向键 `↑` `↓` `←` `→` | 移动 |
  | `+`（加号键） | 发射子弹 |
  | 小键盘 `Enter` | 使用全屏炸弹 |

- **双人对战**：玩家 1 使用 `WASD` / `E` / `Q`；玩家 2 按键如下：

  | 玩家 2 按键 | 功能 |
  |:---|:---|
  | `8` `4` `5` `6` | 上 / 左 / 下 / 右 移动 |
  | 小键盘 `Enter` | 发射子弹 |
  | 主键盘 `Enter` | 使用全屏炸弹 |

> 注：Qt 对主键盘回车（`Qt::Key_Return`）与小键盘回车（`Qt::Key_Enter`）区分绑定，上表按代码中的实际绑定标注。

### 道具系统

| 道具 | 效果 |
|:---|:---|
| 加血道具 | 恢复 30 点生命值（不超过生命上限 `maxHp`） |
| 武器升级 | 提升武器火力档位（初始 0 级，最高升至 5 级） |
| 无敌道具 | 短暂无敌（180 个计时帧，约 3.6 秒），期间免疫碰撞伤害 |

---

## 源码构建

### 环境依赖

- **Qt 6**（需包含 **Qt Widgets** 与 **Qt Multimedia** 模块，已在 Qt 6.8.3 下通过 MinGW 编译与运行验证）
- **CMake** ≥ 3.16，支持 **C++17** 的编译器（MSVC 构建已在 `CMakeLists.txt` 中配置 `/utf-8`）

### 1. 下载并解压资源

源码仓库不包含约 20 MB 的图片与音效文件。请先从 Releases 下载 [`res.zip`](https://github.com/lixiaoshuai-git/PlaneBattle/releases/download/v1.0.0/res.zip)，解压到**项目根目录**，确认根目录下出现 `res/` 文件夹：

```text
PlaneBattle/
├── res/           ← 解压生成（含 50 个图片 / 音效 / 图标文件，与 res.qrc 清单一一对应）
├── res.qrc
├── CMakeLists.txt
└── ...
```

> `res.qrc` 中列出的 50 个文件全部位于 `res/` 内。若缺少 `res/`，CMake 的 `AUTORCC` 会在构建时报找不到资源文件。

### 2. 命令行构建

```bash
# 配置（将路径替换为本机 Qt 6 对应套件的安装路径，例如 C:/Qt/6.8.3/mingw_64）
cmake -S . -B build -DCMAKE_PREFIX_PATH=<你的 Qt6 套件路径> -DCMAKE_BUILD_TYPE=Release

# 编译（单配置生成器如 MinGW Makefiles / Ninja 产物在 build/ 下；多配置如 MSVC 在 build/Release/ 下）
cmake --build build --config Release --parallel
```

在 Windows 上也可以直接用 **Qt Creator** 打开项目根目录的 `CMakeLists.txt`，配置好 Qt 6 Kit 后直接点击运行。若使用 MinGW，请确保编译器与 Qt 套件的 MinGW 版本一致。

---

## 项目结构

```text
PlaneBattle/
├── main.cpp                    # 程序入口（创建 QApplication 与主窗口 Widget）
├── widget.* / widget.ui        # 主窗口：主菜单、状态切换、暂停菜单、计时器与键盘分发
├── before.*                    # 主菜单标题绘制（Before::draw）
├── play01.* / play02.* / play03.*  # 单人 / 双人合作 / 双人对战 三套玩法逻辑
├── plane.*                     # 玩家飞机（移动、射击、升级、无敌帧）
├── enemy.* / enemybullet.*     # 普通敌机与敌机子弹
├── boss.* / boss2.*            # 两类 Boss
├── bossbullet.* / bossbullet2.* # Boss 弹幕
├── bullet.* / bomb.* / prop.*  # 我方子弹、爆炸动画与掉落道具
├── map.* / music.*             # 滚动地图背景与 QSoundEffect 音效管理
├── scoremanager.*              # 本地最高分读写（highscore.dat）
├── over.*                      # 结算界面
├── config.h                    # 全局常量配置（窗口尺寸、伤害、道具与 Boss 参数）
├── res.qrc                     # Qt 资源清单（前缀 /new）
├── docs/screenshots/           # README 展示截图
└── .github/workflows/build.yml # CI：Windows + Qt 6 下载资源包并执行 CMake 构建
```

## 许可

本项目采用 [MIT License](LICENSE) 开源 © 2026 苑泽宇 (Alan)。
