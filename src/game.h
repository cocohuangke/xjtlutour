#pragma once
#include <graphics.h>
#include <ctime>
#include "maze.h"
#include "astarfinder.h"
#include "sprite.h"
#include "sound.h"
#include "menu.h"
#include "room.h"
#include "mission.h"

#define gsStarting  0
#define gsRunning   1
#define gsMainMenu  2
#define gsPauseMenu 3
#define gsHelp      4
#define gsEnding    5
#define gsAbout     6
#define gsExit      7

// 计时器
class TTimer
{
private:
	bool is_start = false;
	clock_t start = 0;
public:
	// 等待特定毫秒数（替代sleep函数）
	bool waitFor(clock_t s)
	{
		if (is_start) {
			if ((start + s) <= clock()) {
				is_start = false;
				return true;
			}
			else {
				return false;
			}
		}
		else {
			start = clock();
			is_start = true;
			return false;
		}
	}
};

// 游戏对象
class CGame {
private:
	// 游戏状态
	int mGameState = gsMainMenu;
	// 地图对象
	CMazeMap mMap;
	// A*寻路算法对象
	CAStarFinder mFinder;
	// 信息窗口对象
	CRoomManager mRoomManager;
	// 玩家对象
	CPlayer mPlayer = CPlayer(&mMap, &mFinder);
	// NPC对象
	CNPChar mXPHen = CNPChar(&mMap, &mFinder);
	CNPChar mXPOwl = CNPChar(&mMap, &mFinder);
	CNPChar mXPCat = CNPChar(&mMap, &mFinder);
	// 任务对象
	CMissionManager mMissionManager;
	// 菜单对象
	CMenu mMenu;

	// 声音对象
	CSound mSound;

	// 时钟记录变量
	clock_t mTimeStart = 0;
	clock_t mTimeNow = 0;
	clock_t mTimeSave = 0;

	// 绘制运行时画面
	void render();
	// 接收用户键盘输入指令
	int getCommand();
	// 分派指令
	void dispatchCommand(int _cmd);
public:
	// 初始化游戏
	void initGame();
	// 运行游戏
	void runGame();
	// 关闭游戏
	void closeGame();
};


