#pragma once
#include <graphics.h>
#include <stdio.h>
#include <fstream>
#include <string>
#include <vector>
#include <map>
using namespace std;

// 房间结构
struct Room {
	wstring mName;
	wstring mNote;
	wstring mImgfile;
	int mScore = 0;
	int mLevel = 0;
};

#define SHOW_DELAY 150
// 房间管理
class CRoomManager {
private:
	// 所有房间数据，以map方式存储
	map<DWORD, Room> mRoomMap;
	// 显示房间基本信息时所需要的坐标信息
	RECT mWinR = { NULL };
	RECT mNameR = { NULL };
	RECT mNoteR = { NULL };
	// 动态加载的当前房屋信息
	IMAGE mRoomPic;
	Room mRoom;
	// 是否显示，采用倒计时方式
	int mShow = 0;
public:
	void init(wstring filename);
	int checkRoom(DWORD key);
	void draw();
	void hideRoom();
};