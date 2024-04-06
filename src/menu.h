#pragma once
#include <easyx.h>
#include <conio.h>
#include <sstream>
#include <fstream>
#include <vector>

using namespace std;

#define	CMD_UP			1
#define	CMD_DOWN		2
#define	CMD_LEFT		4
#define	CMD_RIGHT		8
#define	sCMD_UP			16
#define	sCMD_DOWN		32
#define	sCMD_LEFT		64
#define	sCMD_RIGHT		128
#define	CMD_QUIT		256

#define CMD_PLAY      1
#define CMD_TWOPLAYER 2
#define CMD_EXIT      3
#define CMD_HELP      4

// 简易的按钮实现
class CButton {
public:
	int mResultState;
	int mx, my, mw, mh;
	RECT mrect;
	wstring mText;

	COLORREF fillcolor = WHITE;
	COLORREF linecolor = BLACK;
	COLORREF textcolor = BLACK;
	UINT uFormat;

	CButton(int resultState, int x, int y, int w, int h, wstring text)
	{
		uFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE;
		mResultState = resultState;
		mx = x;
		my = y;
		mw = w;
		mh = h;
		mText = text;
		mrect = { mx, my, mx + mw, my + mh };
	}
	
	void drawButton()
	{
		setfillcolor(fillcolor);
		setlinecolor(linecolor);
		settextcolor(textcolor);
		settextstyle(16, 0, L"宋体");
		fillrectangle(mx, my, mx + mw, my + mh);
		drawtext(mText.c_str(), &mrect, uFormat);
	}

	// 判定是否在区域中
	bool isInButton(int x, int y)
	{
		if (x > mrect.left && x < mrect.right && y > mrect.top && y < mrect.bottom)
			return true;
		else
			return false;
	}
};

// 菜单对象
class CMenu {
private:
	vector<CButton> btnList;
	IMAGE background;

	void appendButton(CButton btn);
	void _showMenu();
	void clean();
	// 显示并等待按键被响应，返回相应的ID值
	int getMenuClick();

	// 显示主菜单
	int showMainMenu();
	// 显示暂停菜单
	int showPauseMenu();
	// 显示帮助画面
	int showHelp();
	// 显示倒计时
	int showReady();
	// 显示游戏通关画面
	int showEnding();
	// 显示游戏团队人员表
	int showAbout();

public:
	void init(WCHAR* filename);
	// 根据参数显示相应的页面，返回结果游戏状态
	int show(int state);
};


