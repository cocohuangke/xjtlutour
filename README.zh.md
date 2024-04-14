# XJTLU Tour - 西浦校园导览

一款面向西交利物浦大学（XJTLU）新生的校园探索游戏。玩家操控校园吉祥物在虚拟校园地图上探索，通过完成关卡任务逐步熟悉校园的生活区、教学区和运动区。

## 项目简介

XJTLU Tour 是一款基于真实校园卫星图的 2D 探索游戏。玩家以点击方式在校园地图上移动，角色通过 A\* 寻路算法自动导航至目标位置。进入建筑物时弹出介绍窗口，同时设有分关卡的任务系统，引导新生逐步了解校园的食堂、宿舍、教学楼、运动场等重要地点。

**目标用户**：西交利物浦大学入学新生

**核心目标**：通过游戏化方式帮助新生快速熟悉校园环境，减少入学初期的陌生感

## 功能特性

- **校园地图探索**：基于真实校园卫星图的可滚动地图，点击任意位置即可自动导航
- **A\* 寻路算法**：8 方向智能寻路，自动规避建筑与障碍
- **建筑物信息系统**：进入建筑触发信息弹窗，展示建筑名称、介绍和实景图片
- **关卡任务系统**：3 个关卡覆盖校园三大区域，21 项任务引导探索
- **NPC 巡逻系统**：3 个校园吉祥物 NPC 在各自区域巡逻，碰撞扣分
- **音效系统**：背景音乐、任务完成音效、碰撞音效
- **菜单系统**：主菜单、暂停菜单、帮助说明、倒计时开场

## 游戏控制

| 操作 | 方式 |
|------|------|
| 移动 | 鼠标左键点击地图目标位置 |
| 暂停 | `ESC` 键 |
| 菜单选择 | 鼠标点击按钮 |

## 技术栈

| 组件 | 技术 |
|------|------|
| 编程语言 | C++ (C++17) |
| 图形库 | [EasyX](https://easyx.cn) (Windows GDI 封装) |
| 音频 | Windows Multimedia API (`mciSendString`) |
| IDE | Visual Studio 2022 |
| 编译工具集 | MSVC v143 |
| 目标平台 | Windows x64 |

## 项目结构

```
xjtlu-tour/
├── src/                          # 源代码与 VS 项目
│   ├── main.cpp                  # 程序入口
│   ├── game.h / game.cpp         # 游戏主循环与状态机
│   ├── maze.h / maze.cpp         # 校园地图与迷宫系统
│   ├── astarfinder.h / .cpp      # A* 寻路算法
│   ├── sprite.h / sprite.cpp     # 精灵系统（玩家 + NPC）
│   ├── room.h / room.cpp         # 建筑物信息系统
│   ├── mission.h / mission.cpp   # 关卡任务系统
│   ├── menu.h / menu.cpp         # 菜单界面
│   ├── sound.h / sound.cpp       # 音频控制
│   ├── tools.h / tools.cpp       # 工具函数（CSV 解析、透明绘图）
│   ├── define.h                  # 全局定义
│   ├── fileio.h                  # 文件 I/O
│   ├── testfinder.cpp            # A* 算法独立测试
│   ├── xjtlu-tour.sln            # VS 解决方案
│   ├── xjtlu-tour.vcxproj        # VS 项目文件
│   ├── xjtlutour.vcxproj         # VS 项目文件（备选）
│   ├── res/                      # 资源文件
│   │   ├── xjtlumap.jpg          # 校园实景地图
│   │   ├── xjtlumaze.png         # 色键迷宫图（编码建筑区域）
│   │   ├── xpbird.png            # 玩家精灵（西浦鸟）
│   │   ├── xphen.png             # NPC 精灵（鸡）
│   │   ├── xpowl.png             # NPC 精灵（猫头鹰）
│   │   ├── xpcat.png             # NPC 精灵（猫）
│   │   ├── missions.csv          # 任务数据
│   │   ├── rooms.csv             # 建筑信息数据
│   │   ├── xphenpath.csv         # NPC 鸡巡逻路线
│   │   ├── xpowlpath.csv         # NPC 猫头鹰巡逻路线
│   │   ├── xpcatpath.csv         # NPC 猫巡逻路线
│   │   ├── Help.txt              # 游戏帮助文本
│   │   ├── welcome.jpg           # 欢迎界面图片
│   │   ├── win.png               # 通关界面图片
│   │   ├── *.mp3                 # 音频资源（bgm、goal、hit、readygo、prelude 等）
│   │   └── ...                   # 其他图片资源
├── doc/                          # 设计文档
│   ├── design.md                 # 设计文档（英文）
│   └── design.zh.md              # 设计文档（中文）
├── workplace/                    # 设计素材与原始资料
│   ├── campus_map.pdf            # 校园官方地图
│   ├── *.psd                     # Photoshop 设计稿
│   └── *.png / *.jpg             # 概念图与截图
├── README.md                     # 项目说明（英文）
└── README.zh.md                  # 项目说明（中文）
```

## 构建指南

### 前置条件

1. **Visual Studio 2022**（或 2019，需 v143 工具集）
2. **EasyX 图形库**：从 [easyx.cn](https://easyx.cn) 下载并安装

### 构建步骤

1. 克隆或下载本项目
2. 安装 EasyX 库（将 `graphics.h` 和 `easyx.h` 复制到 VS include 目录，`lib` 文件复制到 lib 目录）
3. 打开 `src/xjtlu-tour.sln`
4. 选择 **x64 | Debug** 或 **x64 | Release** 配置
5. 生成解决方案（`Ctrl+Shift+B`）
6. 运行（`F5` 或 `Ctrl+F5`）

### 运行注意

- 程序启动时需确保 `res/` 目录与可执行文件在同一工作目录下
- 屏幕分辨率建议 1280×860 或以上

## 架构概览

```
main.cpp
  └── CGame                          游戏主控制器
        ├── CMazeMap                  校园地图（卫星图 + 色键迷宫）
        ├── CAStarFinder              A* 寻路引擎
        ├── CPlayer                   玩家角色（西浦鸟）
        ├── CNPChar × 3               NPC（鸡/猫头鹰/猫）
        ├── CRoomManager              建筑信息弹窗管理
        ├── CMissionManager           关卡任务管理
        ├── CMenu                     菜单界面
        └── CSound                    音频播放
```

## 数据驱动

游戏内容通过 CSV 文件配置，无需修改代码即可扩展：

- **`missions.csv`**：关卡任务定义（关卡号, 任务号, 任务名, 建筑标识, 分值）
- **`rooms.csv`**：建筑信息（建筑标识, 名称, 描述, 图片路径, 分值, 关卡）
- **`xphenpath.csv` / `xpowlpath.csv` / `xpcatpath.csv`**：NPC 巡逻路线（建筑标识序列）

## 联系方式

如有任何问题，请联系：ke.huang23@xjtlu.edu.cn


