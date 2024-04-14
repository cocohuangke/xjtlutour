#pragma once
#include <easyx.h>
#include <vector>
#include <set>
#include <map>
#include <string>
using namespace std;

// 使用后三字节颜色代表当前位置的情况
#define itROAD 0x00FFFFFF
#define itWALL 0x00000000
// 其他任何值均代表建筑物
/*#define LIFE_CANTEEN  0xFFAA00
#define LIFE_WY08     0xFFAA80
#define LIFE_WY07     0xFFAA70
#define LIFE_WY06     0xFFAA60
#define LIFE_WY05     0xFFAA50
#define LIFE_WY04     0xFFAA40
#define LIFE_WY03     0xFFAA30
#define LIFE_WY0102   0xFFAA10
#define LIFE_WX05     0xFFBB50
#define LIFE_WX04     0xFFBB40
#define LIFE_WX03     0xFFBB30
#define LIFE_MBA      0xFFBB00
#define LIFE_WX02     0xFFCC20
#define LIFE_WX01     0xFFCC10
#define LIFE_PLAZA    0xFFCC00
#define LIFE_PLAZA1   0xFFCC40
#define LIFE_PLAZA2   0xFFCC30

#define NORTH_FB       0x88AA10
#define NORTH_CB       0x88AA20
#define NORTH_HALL     0x88BB00
#define NORTH_XJTI01   0x88BB10
#define NORTH_XJTI02   0x88BB20
#define NORTH_XJTI03   0x88BB30
#define NORTH_XJTI04   0x88BB40
#define NORTH_XJTI05   0x88BB50
#define NORTH_XJTI06   0x88BB60
#define NORTH_XJTI07   0x88BB70
#define NORTH_XJTI08   0x88BB80
#define NORTH_XJTI09   0x88BB90
#define NORTH_XJTI10   0x88BBA0
#define NORTH_SA       0x88CC10
#define NORTH_SB       0x88CC20
#define NORTH_SC       0x88CC30 
#define NORTH_SD       0x88CC40
#define NORTH_PB       0x88CC50
#define NORTH_PLAZA    0x88CC60
#define NORTH_TOWER    0x88CC70
#define NORTH_EE       0x88CC80
#define NORTH_MB       0x88CC90
#define NORTH_EB       0x88CCA0

#define SOUTH_AS       0x11AA10
#define SOUTH_IR       0x11AA20
#define SOUTH_BS       0x11AA30
#define SOUTH_IA       0x11AA40
#define SOUTH_HS       0x11AA60
#define SOUTH_ES       0x11BB10
#define SOUTH_DB       0x11BB20
#define SOUTH_BSKBALL  0x11CC10
#define SOUTH_FTBALL   0x11CC20
#define SOUTH_TENNIS   0x11CC30
#define SOUTH_GYM      0x11CC40*/

extern map<wstring, DWORD> Building;

class CMazeMap {
public:
    DWORD* mMazeBuff;
    IMAGE mMap;
    IMAGE mMaze;
    // 单元对应缩放比例
    int mCellSize = 4;
    int mMaxRow = 0;
    int mMaxCol = 0;
    int mOffx = 0;
    int mOffy = 0;

    void initMazeMap(WCHAR* mapfile, WCHAR* mazefile, int cellsize);

    bool isRoad(int x, int y) const;
    bool isWall(int x, int y) const;
    bool isBuilding(int x, int y) const;
    DWORD getPixel(int x, int y) const;
    DWORD getPixel(POINT p) const;
    void setPixel(int x, int y, DWORD c);
    POINT findBuilding(DWORD key);
 
    // 绘制相关
    // 将屏幕坐标点转换为迷宫坐标点
    POINT toMazePoint(int x, int y);
    // 将迷宫坐标点转换为屏幕坐标点
    POINT toScreenPoint(int x, int y);
    void clearScreen(COLORREF color);               // 清空地图为RGB颜色(带有网格)
    void drawCell(int x, int y, COLORREF color);    // 在x，y位置画颜色为RGB的方格
    void drawMaze();
    void drawMap();
    void autoCenter(POINT p);
};

// 工具函数：对原始图像进行重新采样
void sampling(WCHAR* srcfile, WCHAR* dstfile, int cellsize = 4);