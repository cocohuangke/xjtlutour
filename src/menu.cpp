#include "game.h"
#include "menu.h"

void CMenu::init(WCHAR* filename)
{
	loadimage(&background, filename, getwidth(), getheight());
}

void CMenu::appendButton(CButton btn)
{
	btnList.push_back(btn);
}

// 显示并等待按键被响应，返回游戏状态结果值
int CMenu::show(int state)
{
	switch (state) {
	case gsStarting:
		state = showReady();
		break;
	case gsMainMenu:
		state = showMainMenu();
		break;
	case gsPauseMenu:
		state = showPauseMenu();
		break;
	case gsHelp:
		state = showHelp();
		break;
	case gsEnding:
		state = showEnding();
		break;
	case gsAbout:
		showAbout();
		state = gsRunning;
		break;
	}
	return state;
}

int CMenu::showMainMenu()
{
	btnList.clear();
	//主菜单按钮与界面
	appendButton(CButton(gsStarting, getwidth() / 2 - 50, getheight() / 2, 200, 80, L"开始游戏"));
	appendButton(CButton(gsExit, getwidth() / 2 - 50, getheight() / 2 + 100, 200, 80, L"退出游戏"));
	_showMenu();
	return getMenuClick();
}

int CMenu::showPauseMenu()
{
	btnList.clear();
	appendButton(CButton(gsRunning, getwidth() / 2 - 50, getheight() / 2, 200, 80, L"继续游戏"));
	appendButton(CButton(gsStarting, getwidth() / 2 - 50, getheight() / 2 + 100, 200, 80, L"重新开始"));
	appendButton(CButton(gsHelp, getwidth() / 2 - 50, getheight() / 2 + 200, 200, 80, L"游戏帮助"));
	appendButton(CButton(gsExit, getwidth() / 2 - 50, getheight() / 2 + 300, 200, 80, L"退出游戏"));
	_showMenu();
	return getMenuClick();
}

void CMenu::_showMenu()
{
	cleardevice();
	settextcolor(BLACK);
	settextstyle(24, 0, L"宋体");
	setbkmode(TRANSPARENT);
	putimage(0, 0, &background);
	for (int i = 0; i < btnList.size(); i++) {
		btnList[i].drawButton();
	}
	FlushBatchDraw();
}

int CMenu::getMenuClick()
{
	MOUSEMSG m;
	while (true) {
		FlushMouseMsgBuffer();
		m = GetMouseMsg();
		if (m.mkLButton) {
			for (int i = 0; i < btnList.size(); i++) {
				if (btnList[i].isInButton(m.x, m.y))
					return btnList[i].mResultState;
			}
		}
	}
}

void CMenu::clean()
{
	int k;
	while (1) {
		if (_kbhit()) {
			k = _getch();
			if (0 == k || 0xE0 == k) k = _getch();
		}
		else break;
	}
}

int CMenu::showEnding()
{
	return gsExit;
}

int CMenu::showAbout()
{
	return gsMainMenu;
}

int CMenu::showHelp()
{
	cleardevice();
	settextcolor(WHITE);
	settextstyle(24, 0, L"微软雅黑");
	outtextxy(20, 20, L"游戏说明");

	// 打开帮助文件
	wifstream helpFile(L"res\\Help.txt");
	helpFile.imbue(std::locale(""));

	wstring line;
	int row = 3;
	int fontheight = 16;
	settextstyle(fontheight, 0, L"宋体");
	if (helpFile.is_open()) {
		while (!helpFile.eof())
		{
			getline(helpFile, line, L'\n');//读入整行
			outtextxy(40, 10 + (int)(1.2 * row * fontheight), line.c_str());
			row++;
		}
	}
	else {
		MessageBox(NULL, L"帮助文件丢失", L"错误", MB_ICONEXCLAMATION | MB_SYSTEMMODAL);
		exit(1);
		return gsExit;
	}

	row += 2;
	settextstyle(24, 0, L"宋体");
	outtextxy(20, (int)(1.2 * row * fontheight), L"按 ESC 键返回主菜单");

	clean();
	FlushBatchDraw();
	getmessage(EX_KEY);

	helpFile.close();
	return gsPauseMenu;
}

// 显示倒计时
int CMenu::showReady()
{
	settextstyle(150, 0, L"Impact");
	setbkmode(TRANSPARENT);

	RECT r = { 0, 0, getwidth(), getheight() };
	clock_t start = 0;
	// 显示倒计时字体逐渐变白
	for (int i = 3; i > 0; i--) {
		// 每次倒计时间隔1秒
		clock_t start = clock();
		while ((clock() - start) < 1000) {
			int tmp = 255 * (clock() - start) / 1000;
			settextcolor(RGB(tmp, tmp, tmp));

			// 显示背景
			putimage(0, 0, &background);
			// 绘制倒计时
			drawtext(to_wstring(i).c_str(), &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
			FlushBatchDraw();
		}
	}

	// 显示游戏开始START!
	start = clock();
	while ((clock() - start) < 500) {
		putimage(0, 0, &background);
		drawtext(L"Start!", &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
		FlushBatchDraw();
	}

	return gsRunning;
}