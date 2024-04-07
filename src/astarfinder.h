#pragma once

#include <vector>
#include <set>
#include <map>
#include "maze.h"
using namespace std;
#define SQRT2 1.41421356237

// 路径节点
struct PathNode
{
	POINT mPathPoint;	// 节点所处的坐标点
	PathNode* mParent = NULL;		// 该节点的父节点
	double mGx = 0;				// g值, 出发点到当前点的步长
	double mHx = 0;				// h值，为当前点到目标点的距离

	PathNode(int x, int y)
	{ 
		mPathPoint.x = x;
		mPathPoint.y = y;
	}

	void calcHx(int ex, int ey)
	{
		mHx = fabs(mPathPoint.x - ex) + fabs(mPathPoint.y - ey);
	}
};

// 比较函数结构，用于muiltset插入元素时按路径总长自动比较大小
struct NodeCompare
{
	bool operator() (const PathNode* node1, const PathNode* node2) const
	{
		return node1->mGx + node1->mHx < node2->mGx + node2->mHx;
	}
};

// A*寻路算法对象
class CAStarFinder
{
public:
	// multiset为有序的数据集，需要提供比较函数供插入时排序
	typedef multiset<PathNode*, NodeCompare> NodeSet;
	// 有序数据集迭代器
	typedef NodeSet::iterator NodeSetIt;
	CAStarFinder();
	~CAStarFinder();

	void initFinder(CMazeMap* map);
	// 搜寻路径
	// @sx, sy 起始点坐标， @ex， ey目标点坐标
	bool findPath(POINT sp, POINT ep);   // 优化算法
	bool findPathB(POINT sp, POINT ep);  // 原始算法
	// 得到路径容器
	vector<POINT> getPath();
	void drawPath();

private:
	// OPEN表， 存储未遍历过的节点
	NodeSet	mOpen;
	// CLOSED表，存储遍历过的节点
	// 用于排序
	NodeSet	mClose;
	// 是否是目标点
	bool isDestNode(PathNode* node);
	// 在数据集中查找节点
	PathNode* findInList(NodeSet list, int x, int y);
	// 清理
	void clear();
private:
	// 保存最优路径
	vector<POINT> mPath;
	// 生成路径，通过获得目标点的连续父节点直到起始点，反过来就是路径
	void genPath(PathNode* node, int sx, int sy);
private:
	CMazeMap* mMap;
	// 保存访问过的节点，用空间换时间
	byte* mVisited;
	void setVisited(int x, int y);
	bool isVisited(int x, int y);
};
