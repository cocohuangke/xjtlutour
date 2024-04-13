#pragma once
#include <easyx.h>
#include <vector>
#include <algorithm>
#include "maze.h"
#include "astarfinder.h"
using namespace std;

//#define max(x,y) ((x)>(y)?(x):(y))
//#define min(x,y) ((x)<(y)?(x):(y))

class CSprite {
private:
	int mx = 0;
	int my = 0;
	POINT mBirthPos = { NULL };
	IMAGE mImage;
	byte mAlpha = 255;
protected:
	CMazeMap* mMap;
	CAStarFinder* mFinder;

public:
	vector<POINT> mPath;
	int mStep = 0;
	int mSpeed = 0;

	CSprite(CMazeMap* map, CAStarFinder* finder) :mMap(map), mFinder(finder) {};
	void init(WCHAR* filename, POINT birthpoint);
	void reset();
    void setPos(int x, int y);
	void setPos(POINT p);
	POINT getPos();
	void setFlicker();
	void draw(CMazeMap& map);
	virtual bool autoGo();

	RECT getRect();
	RECT getIntersectRect(RECT A, RECT B);
	bool isHit(CSprite& sa);
};

class CPlayer :public CSprite {
public:
	int mScore = 100;

	CPlayer(CMazeMap* map, CAStarFinder* finder) :CSprite(map, finder) {};

	void startGoto(POINT endp);
	void updateScore(int score);
	// 保留函数，以备扩展
	void OnUp() {};
	void OnDown() {};
	void OnLeft() {};
	void OnRight() {};
};

class CNPChar :public CSprite {
private:
	vector<vector<POINT>> mRoutes;
	int mRouteIdx = -1;

public:
	CNPChar(CMazeMap* map, CAStarFinder* finder) :CSprite(map, finder) {};

	void loadPath(wstring filename);
	void appendPath(POINT startp, POINT endp);

	bool autoGo() override;

	void startGo();
	// 保留函数，以备扩展
	void tracePlayer() {};
	void detectPlayer() {};
	void attackPlayer() {};
};