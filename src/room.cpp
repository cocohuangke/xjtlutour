#pragma once
#include <graphics.h>
#include <stdio.h>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include "maze.h"
#include "room.h"
#include "tools.h"

using namespace std;

// CInfoWin类 ----------------------------------------
// 场景显示窗体
void CRoomManager::init(wstring filename)
{
	// 将所有行处理为data[][]结果集中
	vector<vector<wstring>> data;
	readCSV(filename.c_str(), data);

	// 将data[][]结果转换为map[colorkey:scene]格式
	for (int i = 0; i < data.size(); i++) {
		// 取一行数据
		vector<wstring> rec = data[i];
		// 第一列为16进制（字符型）颜色值，转换为DWORD作为map的key值
		//DWORD key = stoul(rec[0], 0, 16);
		DWORD key = Building[rec[0]];
		// 插入map[key]中，自动构建Scene结构
		mRoomMap[key] = { rec[1], rec[2], rec[3], stoi(rec[4]), stoi(rec[5]) };
	}

	mWinR = { 400, 100, getwidth() - 400, getheight() - 300 };
	mNameR = { mWinR.left + 20,
		mWinR.top + (mWinR.bottom - mWinR.top) / 2 + 20,
		mWinR.right - 20,
		mWinR.top + (mWinR.bottom - mWinR.top) / 2 + 60 };
	mNoteR = { mWinR.left + 20,
		mWinR.top + (mWinR.bottom - mWinR.top) / 2 + 60,
		mWinR.right - 20,
		mWinR.top + mWinR.bottom - 20 };
}

int CRoomManager::checkRoom(DWORD key)
{
	if (mRoomMap.find(BGR(key)) == mRoomMap.end()) {
		mShow = 0;
		return 0;
	}

	mRoom = mRoomMap[BGR(key)];
	int w = mWinR.right - mWinR.left - 40;
	int h = w / 3 * 2;
	loadimage(&mRoomPic, mRoom.mImgfile.c_str(), w, h, true);
	setfillcolor(key);
	setbkmode(TRANSPARENT);
	settextcolor(BLACK);
	settextstyle(24, 0, L"微软雅黑");
	mShow = SHOW_DELAY;
	return mRoom.mScore;
}

void CRoomManager::draw()
{
	if (!mShow) return;
	setfillcolor(BLACK);
	fillRectangleAlpha(mWinR.left, mWinR.top, mWinR.right, mWinR.bottom, 128);
//	IMAGE img;
//	loadimage(&img, L"room.png");
//	putImageAlpha(mWinR.left, mWinR.top, &img);
	putimage(mWinR.left + 20, mWinR.top + 20, &mRoomPic);
	drawtext(mRoom.mName.c_str(), &mNameR, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
	drawtext(mRoom.mNote.c_str(), &mNoteR, DT_TOP | DT_WORDBREAK);
	mShow--;
}

void CRoomManager::hideRoom()
{
	mShow = 0;
}



