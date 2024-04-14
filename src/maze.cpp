#include <stdio.h>
#include <conio.h>
#include "maze.h"

#define Point2Addr(x,y,w) ((w)*(y)+(x))

map<wstring, DWORD> Building = {
	{L"LIFE_CANTEEN",0xFFAA00},
	{L"LIFE_WY08",0xFFAA80},
	{L"LIFE_WY07",0xFFAA70},
	{L"LIFE_WY06",0xFFAA60},
	{L"LIFE_WY05",0xFFAA50},
	{L"LIFE_WY04",0xFFAA40},
	{L"LIFE_WY03",0xFFAA30},
	{L"LIFE_WY0102",0xFFAA10},
	{L"LIFE_SHOPS",0xFFAAB0},
	{L"LIFE_WX05",0xFFBB50},
	{L"LIFE_WX04",0xFFBB40},
	{L"LIFE_WX03",0xFFBB30},
	{L"LIFE_MBA",0xFFBB00},
	{L"LIFE_WX02",0xFFCC20},
	{L"LIFE_WX01",0xFFCC10},
	{L"LIFE_PLAZA",0xFFCC00},
	{L"LIFE_PLAZA1",0xFFCC40},
	{L"LIFE_PLAZA2",0xFFCC30},
	{L"NORTH_FB",0x88AA10},
	{L"NORTH_CB",0x88AA20},
	{L"NORTH_HALL",0x88BB00},
	{L"NORTH_XJTI01",0x88BB10},
	{L"NORTH_XJTI02",0x88BB20},
	{L"NORTH_XJTI03",0x88BB30},
	{L"NORTH_XJTI04",0x88BB40},
	{L"NORTH_XJTI05",0x88BB50},
	{L"NORTH_XJTI06",0x88BB60},
	{L"NORTH_XJTI07",0x88BB70},
	{L"NORTH_XJTI08",0x88BB80},
	{L"NORTH_XJTI09",0x88BB90},
	{L"NORTH_XJTI10",0x88BBA0},
	{L"NORTH_SA",0x88CC10},
	{L"NORTH_SB",0x88CC20},
	{L"NORTH_SC",0x88CC30},
	{L"NORTH_SD",0x88CC40},
	{L"NORTH_PB",0x88CC50},
	{L"NORTH_PLAZA",0x88CC60},
	{L"NORTH_TOWER",0x88CC70},
	{L"NORTH_EE",0x88CC80},
	{L"NORTH_MB",0x88CC90},
	{L"NORTH_EB",0x88CCA0},
	{L"SOUTH_AS",0x11AA10},
	{L"SOUTH_IR",0x11AA20},
	{L"SOUTH_BS",0x11AA30},
	{L"SOUTH_IA",0x11AA40},
	{L"SOUTH_HS",0x11AA60},
	{L"SOUTH_ES",0x11BB10},
	{L"SOUTH_DB",0x11BB20},
	{L"SOUTH_BSKBALL",0x11CC10},
	{L"SOUTH_FTBALL",0x11CC20},
	{L"SOUTH_TENNIS",0x11CC30},
	{L"SOUTH_GYM",0x11CC40},
};

void CMazeMap::initMazeMap(WCHAR* mapfile, WCHAR* mazefile, int cellsize)
{
	loadimage(&mMap, mapfile);
	loadimage(&mMaze, mazefile);
	mMaxRow = mMaze.getheight();
	mMaxCol = mMaze.getwidth();
	mMazeBuff = GetImageBuffer(&mMaze);
	mCellSize = cellsize;
}

// 取得点颜色值（注意，第一字必须节舍去）
DWORD CMazeMap::getPixel(int x, int y) const
{
	if (x < 0 || x >= mMaxCol || y < 0 || y >= mMaxRow)
		return 0;
	return BGR(mMazeBuff[y * mMaxCol + x] & 0x00FFFFFF);
}

DWORD CMazeMap::getPixel(POINT p) const
{
	return getPixel(p.x, p.y);
}
// 设定点颜色
void CMazeMap::setPixel(int x, int y, DWORD c)
{
	if (x < 0 || x >= mMaxCol || y < 0 || y >= mMaxRow)
		return;
	mMazeBuff[y * mMaxCol + x] = c;
}

POINT CMazeMap::findBuilding(DWORD key)
{
	DWORD* buff = GetImageBuffer(&mMaze);
	for (int x = 0; x < mMaxCol; x++) {
		for (int y = 0; y < mMaxRow; y++) {
			DWORD c = buff[y * mMaxCol + x] & 0x00ffffff;
			if (c == key) {
				return { x, y };
			}
		}
	}
	return { 0, 0 };
}
// 判断是否是道路
bool CMazeMap::isRoad(int x, int y) const
{
	// 不能越界
	if (x < 0 || x >= mMaxCol || y < 0 || y >= mMaxRow)
		return false;
	// 等于道路
	if (getPixel(x, y) == itROAD)
		return true;
	// 否则返回0
	return false;
}

// 判定是否为建筑
bool CMazeMap::isBuilding(int x, int y) const
{
	// 不能越界
	if (x < 0 || x >= mMaxCol || y < 0 || y >= mMaxRow)
		return false;

	// 道路、墙、访问过的、待判定的地方，均不可能是建筑
	DWORD c;
	c = getPixel(x, y);
	if (c == itROAD || c == itWALL)
		return false;
	return true;
}

// 判断是否为墙
bool CMazeMap::isWall(int x, int y) const
{
	// 越界则认为是墙
	if (x < 0 || x >= mMaxCol || y < 0 || y >= mMaxRow)
		return true;
	// 等于墙
	if (getPixel(x, y) == itWALL)
		return true;
	// 否则返回false
	return false;
}

// 绘制迷宫地图
void CMazeMap::drawMaze()
{
	cleardevice();
	for (int y = 0; y < mMaxRow; y++) {
		for (int x = 0; x < mMaxCol; x++) {
			drawCell(x, y, getPixel(x, y));
		}
	}
}

// 绘制实景地图
void CMazeMap::drawMap()
{
	cleardevice();
	putimage(0, 0, getwidth(), getheight(), &mMap, -mOffx, -mOffy);
}

void CMazeMap::clearScreen(COLORREF color)
{
	for (int y = 0; y < mMaxRow; y++) {
		for (int x = 0; x < mMaxCol; x++) {
			drawCell(x, y, color);
		}
	}
}

// 绘制单元格
void CMazeMap::drawCell(int x, int y, COLORREF color)
{
	setfillcolor(color);
	
	solidrectangle(mOffx + x * mCellSize,
		mOffy + y * mCellSize, 
		mOffx + mCellSize + x * mCellSize, 
		mOffy + mCellSize + y * mCellSize);
}

// 将屏幕坐标转换为迷宫坐标
POINT CMazeMap::toMazePoint(int x, int y)
{
	return { (x - mOffx) / mCellSize, (y - mOffy) / mCellSize };
}

// 将迷宫坐标点转换为屏幕坐标点
POINT CMazeMap::toScreenPoint(int x, int y)
{
	return { x * mCellSize + mOffx, y * mCellSize + mOffy };
}

// 以p点为中心点，自动将地图居中
void CMazeMap::autoCenter(POINT p)
{
	int offx, offy;

	offx = getwidth() / 2  - p.x * mCellSize;
	offy = getheight() / 2 - p.y * mCellSize;
	if (offx < getwidth() - mMaxCol * mCellSize) offx = getwidth() - mMaxCol * mCellSize;
	if (offy < getheight() - mMaxRow * mCellSize) offy = getheight() - mMaxRow * mCellSize;
	if (offx > 0) offx = 0;
	if (offy > 0) offy = 0;
	mOffx = offx;
	mOffy = offy;
}

// 重新采样工具函数-----------------------------
// 采样颜色次数
struct ColorCount {
	DWORD color; // 采样颜色
	int count;   // 颜色出现次数
};


// 采样函数
// srcfile为源文件, dstfile为目标文件
void sampling(WCHAR* srcfile, WCHAR* dstfile, int cellsize)
{
	vector<ColorCount> colorList;

	IMAGE map;
	loadimage(&map, srcfile);
	DWORD* buff = GetImageBuffer(&map);

	int mapWidth = map.getwidth();
	int mapHeight = map.getheight();

	initgraph(mapWidth / cellsize, mapHeight / cellsize);

	// 遍历整个地图，x和y方向遍历次数均除以cellsize
	for (int x = 0; x < mapWidth / cellsize; x++) {
		for (int y = 0; y < mapHeight / cellsize; y++) {
			// 清空采样颜色数组
			colorList.clear();

			// 对采样矩形进行遍历
			for (int xx = 0; xx < cellsize; xx++) {
				for (int yy = 0; yy < cellsize; yy++) {
					// 获取采样点颜色
					DWORD c = buff[Point2Addr(x * cellsize + xx, y * cellsize + yy, mapWidth)] & 0x00FFFFFF;
					// 增量记录每个颜色出现的次数
					bool bfound = false;
					// 线性查找显存颜色列表
					for (int k = 0; k < colorList.size(); k++) {
						// 在颜色表中存在，则将此颜色计数增加1
						if (colorList[k].color == c) {
							colorList[k].count += 1;
							bfound = true;
							break;
						}
					}
					// 当前采样颜色中未发现，将新的颜色添加进colorList中
					if (!bfound)
						colorList.push_back({ c, 1 });
				}
			}

			// 查找出现次数最多的颜色
			int max = 0;
			DWORD cellcolor = WHITE;
			for (int k = 0; k < colorList.size(); k++) {
				if (colorList[k].count > max) {
					cellcolor = colorList[k].color;
					max = colorList[k].count;
				}
			}
			// 将此颜色输出到屏幕上
			putpixel(x, y, BGR(cellcolor));
		}
	}

	FlushBatchDraw();
	_getch();
	// 将屏幕图像保存到文件中
	saveimage(dstfile);
}

/*
void main()
{
	// 直接使用
	sampling(L"res\\xjtlumask1.png", L"res\\test.png");
}
*/