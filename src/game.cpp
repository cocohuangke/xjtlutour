#include "game.h"
#include "sprite.h"
#include "room.h"

void CGame::initGame()
{
	// 初始化地图对象
	mMap.initMazeMap(L"res\\xjtlumap.jpg", L"res\\xjtlumaze.png", 4);
	// 初始化寻路对象
	mFinder.initFinder(&mMap);
	// 初始化玩家对象
	mPlayer.init(L"res\\xpbird.png", { 18,234 });
	mXPHen.init(L"res\\xphen.png", { 144, 110 });
	// 加载巡逻路径
	mXPHen.loadPath(L"res\\xphenpath.csv");
/*	mXPHen.appendPath(mMap.findBuilding(Building[L"LIFE_CANTEEN"]), mMap.findBuilding(Building[L"LIFE_PLAZA"]));
	mXPHen.appendPath(mMap.findBuilding(Building[L"LIFE_PLAZA"]), mMap.findBuilding(Building[L"LIFE_WX01"]));
	mXPHen.appendPath(mMap.findBuilding(Building[L"LIFE_WX01"]), mMap.findBuilding(Building[L"LIFE_WX05"]));
	mXPHen.appendPath(mMap.findBuilding(Building[L"LIFE_WX05"]), mMap.findBuilding(Building[L"LIFE_CANTEEN"]));
*/
	mXPOwl.init(L"res\\xpowl.png", { 137, 100 });
	// 加载巡逻路径
	mXPOwl.loadPath(L"res\\xpowlpath.csv");
/*	mXPOwl.appendPath(mMap.findBuilding(Building[L"NORTH_FB"]), mMap.findBuilding(Building[L"NORTH_CB"]));
	mXPOwl.appendPath(mMap.findBuilding(Building[L"NORTH_CB"]), mMap.findBuilding(Building[L"NORTH_SD"]));
	mXPOwl.appendPath(mMap.findBuilding(Building[L"NORTH_SD"]), mMap.findBuilding(Building[L"NORTH_SA"]));
	mXPOwl.appendPath(mMap.findBuilding(Building[L"NORTH_SA"]), mMap.findBuilding(Building[L"NORTH_PLAZA"]));
	mXPOwl.appendPath(mMap.findBuilding(Building[L"NORTH_PLAZA"]), mMap.findBuilding(Building[L"NORTH_EE"]));
	mXPOwl.appendPath(mMap.findBuilding(Building[L"NORTH_EE"]), mMap.findBuilding(Building[L"NORTH_TOWER"]));
	mXPOwl.appendPath(mMap.findBuilding(Building[L"NORTH_TOWER"]), mMap.findBuilding(Building[L"NORTH_HALL"]));
	mXPOwl.appendPath(mMap.findBuilding(Building[L"NORTH_HALL"]), mMap.findBuilding(Building[L"NORTH_FB"]));
*/
	mXPCat.init(L"res\\xpcat.png", { 150, 120 });
	// 加载巡逻路径
	mXPCat.loadPath(L"res\\xpcatpath.csv");
/*	mXPCat.appendPath(mMap.findBuilding(Building[L"SOUTH_AS"]), mMap.findBuilding(Building[L"SOUTH_IR"]));
	mXPCat.appendPath(mMap.findBuilding(Building[L"SOUTH_IR"]), mMap.findBuilding(Building[L"SOUTH_IA"]));
	mXPCat.appendPath(mMap.findBuilding(Building[L"SOUTH_IA"]), mMap.findBuilding(Building[L"SOUTH_BS"]));
	mXPCat.appendPath(mMap.findBuilding(Building[L"SOUTH_BS"]), mMap.findBuilding(Building[L"SOUTH_HS"]));
	mXPCat.appendPath(mMap.findBuilding(Building[L"SOUTH_HS"]), mMap.findBuilding(Building[L"SOUTH_ES"]));
	mXPCat.appendPath(mMap.findBuilding(Building[L"SOUTH_ES"]), mMap.findBuilding(Building[L"SOUTH_DB"]));
	mXPCat.appendPath(mMap.findBuilding(Building[L"SOUTH_DB"]), mMap.findBuilding(Building[L"SOUTH_BSKBALL"]));
	mXPCat.appendPath(mMap.findBuilding(Building[L"SOUTH_BSKBALL"]), mMap.findBuilding(Building[L"SOUTH_FTBALL"]));
	mXPCat.appendPath(mMap.findBuilding(Building[L"SOUTH_FTBALL"]), mMap.findBuilding(Building[L"SOUTH_TENNIS"]));
	mXPCat.appendPath(mMap.findBuilding(Building[L"SOUTH_TENNIS"]), mMap.findBuilding(Building[L"SOUTH_GYM"]));
	mXPCat.appendPath(mMap.findBuilding(Building[L"SOUTH_GYM"]), mMap.findBuilding(Building[L"SOUTH_AS"]));
*/
	// 初始化场景对象
	mRoomManager.init(L"res\\rooms.csv");
	// 初始化任务对象
	mMissionManager.init(L"res\\missions.csv", L"res\\win.png");
	// 初始化菜单对象
	mMenu.init(L"res\\welcome.jpg");
	// 初始化声音对象
	mSound.initSound(L"res\\bgm.mp3", L"BGM");
	mSound.initSound(L"res\\goal.mp3", L"goal");
	mSound.initSound(L"res\\hit.mp3", L"hit");
	mSound.initSound(L"res\\readygo.mp3", L"readygo");
	mSound.initSound(L"res\\prelude.mp3", L"prelude");
}

void CGame::render()
{
	cleardevice();
	//绘制地图
	mMap.drawMap();
	// 绘制角色
	mXPHen.draw(mMap);
	mXPOwl.draw(mMap);
	mXPCat.draw(mMap);
	mPlayer.draw(mMap);
	// 绘制场景窗口，若有的话话
	mRoomManager.draw();
	mMissionManager.draw();

	//绘制分数
	settextcolor(BLACK);
	settextstyle(16, 0, L"宋体");
	outtextxy(10, 10, (L"玩家1用时 " + to_wstring((mTimeNow - mTimeStart) / 1000) + L"." + to_wstring((mTimeNow - mTimeStart) % 1000) + L"s").c_str());

	outtextxy(getwidth() - 200, 10, (L"玩家得分:" + to_wstring(mPlayer.mScore)).c_str());

	FlushBatchDraw();
}

void CGame::runGame()
{
	BeginBatchDraw();

	mXPHen.startGo();
	mXPOwl.startGo();
	mXPCat.startGo();

	mTimeStart = clock(); //开始计时
	TTimer timer;
	while (true) {
		if (mGameState == gsRunning) {
			mTimeNow = clock();
			if (timer.waitFor(10)) {				// 等待秒
				dispatchCommand(getCommand());		// 获取操作

				// 到达了终点
				if (mPlayer.autoGo()) {
					DWORD key = mMap.getPixel(mPlayer.getPos());
					int score = mRoomManager.checkRoom(key);
					score += mMissionManager.checkMission(key);
					if (score > 0)
						mSound.playSound(L"goal");
					mPlayer.updateScore(score);
				}
				mXPHen.autoGo();
				mXPOwl.autoGo();
				mXPCat.autoGo();
				mMap.autoCenter(mPlayer.getPos());
				render();
				if (mPlayer.isHit(mXPHen) || mPlayer.isHit(mXPOwl) || mPlayer.isHit(mXPCat)) {
					mPlayer.setFlicker();
					mSound.playSound(L"hit");
					mPlayer.updateScore(-1);
				}
			}
			ExMessage m = { NULL };
			if (peekmessage(&m, EM_MOUSE | EM_KEY)) {
				// 左键单击判断
				if (m.message == WM_LBUTTONDOWN) {
					mRoomManager.hideRoom();
					render();
					mPlayer.startGoto({ m.x, m.y });
					mMap.autoCenter(mPlayer.getPos());
				}
			}
		}
		else if (mGameState == gsExit) {
			return;
		}
		else {
			mTimeSave = clock();
			mSound.pauseSound(L"BGM");
			mSound.playSound(L"prelude", true);
			// 暂停进入菜单界面
			mGameState = mMenu.show(mGameState);
			// 重新开始
			if (mGameState == gsStarting) {
				mTimeStart = clock();
				// 重置
				mPlayer.reset();
				mMap.autoCenter(mPlayer.getPos());
				mSound.playSound(L"readygo", false, 50);
			}
			// 继续游戏
			else {
				mTimeStart += clock() - mTimeSave;
				mSound.playSound(L"BGM", true);
				mSound.pauseSound(L"prelude");
			}
		}
	}
}

void CGame::closeGame()
{
	mSound.closeSound(L"BGM");
	mSound.closeSound(L"goal");
	mSound.closeSound(L"hit");
	mSound.closeSound(L"readygo");
	mSound.closeSound(L"prelude");
}

int CGame::getCommand()
{
	int c = 0;
	if (GetAsyncKeyState(VK_LEFT) & 0x8000)		c |= CMD_LEFT;
	if (GetAsyncKeyState(VK_RIGHT) & 0x8000)	c |= CMD_RIGHT;
	if (GetAsyncKeyState(VK_UP) & 0x8000)		c |= CMD_UP;
	if (GetAsyncKeyState(VK_DOWN) & 0x8000)		c |= CMD_DOWN;
	if (GetAsyncKeyState('A') & 0x8000)		c |= sCMD_LEFT;
	if (GetAsyncKeyState('D') & 0x8000)		c |= sCMD_RIGHT;
	if (GetAsyncKeyState('W') & 0x8000)		c |= sCMD_UP;
	if (GetAsyncKeyState('S') & 0x8000)		c |= sCMD_DOWN;

	if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)	c |= CMD_QUIT;

	return c;
}

void CGame::dispatchCommand(int _cmd)
{
	if (_cmd & CMD_UP) mPlayer.OnUp();
	if (_cmd & CMD_DOWN) mPlayer.OnDown();
	if (_cmd & CMD_LEFT) mPlayer.OnLeft();
	if (_cmd & CMD_RIGHT) mPlayer.OnRight();
	if (_cmd & CMD_QUIT) mGameState = gsPauseMenu;
}



