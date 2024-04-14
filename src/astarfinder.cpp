#include <stdio.h>
#include <conio.h>
#include <vector>
#include "maze.h"
#include "astarfinder.h"
//#define __SHOW_ASTAR__
using namespace std;

CAStarFinder::CAStarFinder()
{
	mMap = NULL;
	mVisited = NULL;
}

CAStarFinder::~CAStarFinder()
{
	clear();
	if (mVisited) free(mVisited);
}

// 初始化网格地图及访问地图
void CAStarFinder::initFinder(CMazeMap* map)
{
	mMap = map;
	// 分配地图空间，用于记录访问过的节点（可以按位存放，再缩小空间需求）
	mVisited = (byte*)malloc(mMap->mMaxCol * mMap->mMaxRow * sizeof(byte));
}

// 清除成员变量所分配的内存，并将访问记录清0
void CAStarFinder::clear()
{
	// 访问记录清0
	memset(mVisited, NULL, mMap->mMaxCol * mMap->mMaxRow * sizeof(byte));
	// mOpen和mClose中的元素均为new出的对象指针，清理时必须手动delete
	if (!mOpen.empty()) {
		for (NodeSetIt it = mOpen.begin(); it != mOpen.end(); it++)
			delete (*it);
	}
	mOpen.clear();
	// mOpen和mClose中的元素均为new出的对象指针，清理时必须手动delete
	if (!mClose.empty()) {
		for (NodeSetIt it = mClose.begin(); it!= mClose.end(); it++)
			delete (*it);
	}
	mClose.clear();
	// mPath中存放的是实体结构POINT，故不必释放每个元素
	mPath.clear();
}

// A*寻路算法实现（优化算法，以空间换时间）
bool CAStarFinder::findPath(POINT sp, POINT ep)
{
	clear();
	// 出发点和终点都不能是墙
	if (mMap->isWall(sp.x, sp.y) || mMap->isWall(ep.x, ep.y))
		return false;

	// 相邻8个方向节点，其x,y值的坐标差值，用于使用循环方式遍历
	int dir[8][2] = { {-1, 0}, {1,0}, {0, -1}, {0, 1}, {-1, -1}, {-1, 1}, {1,-1}, {1,1} };

	// 生成出发点节点，并插入mOpen节点集合中
	PathNode* pstart = new PathNode(sp.x, sp.y);
	pstart->mGx = 0;
	pstart->calcHx(ep.x, ep.y);
	mOpen.insert(pstart);

	PathNode* bestNode = NULL;
	bool found = false;
	while (!mOpen.empty()) {
		// 从mOpen中提取最佳节点（因为是有序集合，故就是第一个节点）
		bestNode = *mOpen.begin();
		// 设置该节点已经访问
		setVisited(bestNode->mPathPoint.x, bestNode->mPathPoint.y);

#ifdef __SHOW_ASTAR__
		// 绘制中间过程，调试用
		mMap->drawCell(bestNode->mPathPoint.x, bestNode->mPathPoint.y, YELLOW);
		FlushBatchDraw();
#endif __SHOW_ASTAR__

		// 从mOpen中移除该节点
		mOpen.erase(mOpen.begin());
		// 将该节点加入mClose中（最后用于释放节点）
		mClose.insert(bestNode);

		// 当距离终点为0，抵达目标点，退出循环
		if (isDestNode(bestNode)) {
			found = true;
			break;
		}
		// 采用循环方式试探8个方向是否有路
		for (int i = 0; i < 8; i++) {
			// 得到相邻的坐标点
			int nx = bestNode->mPathPoint.x + dir[i][0];
			int ny = bestNode->mPathPoint.y + dir[i][1];

			// 判定下一节点是否是通路，只允许出发和到达时穿越建筑，中间部分只能沿道路行走
			// 通路 =（道路 || 出发点建筑 || 目的地建筑）
			if (isVisited(nx, ny) ||                                   // 访问过
				(!mMap->isRoad(nx, ny)                                 // 不是道路
				&& mMap->getPixel(nx, ny) != mMap->getPixel(sp.x, sp.y)    // 不是出发点
				&& mMap->getPixel(nx, ny) != mMap->getPixel(ep.x, ep.y)))  // 不是终点
				continue;

			PathNode* pnext = new PathNode(nx, ny);
			pnext->mParent = bestNode;       // 指定父节点
			// Gx为从起点到pnext点的步长
			// 前四个点为上下左右，步长为1；后四个点为四个角，步长为√2
			pnext->mGx = (i < 4) ? bestNode->mGx + 1 : bestNode->mGx + SQRT2;;
			pnext->calcHx(ep.x, ep.y);           // Hx为pnext点到终点的欧氏距离

			// 插入该节点到mOpen集合中
			mOpen.insert(pnext);
			// 设置该点已访问
			setVisited(nx, ny);

#ifdef __SHOW_ASTAR__
			// 绘制中间过程，调试用
			mMap->drawCell(nx, ny, BLUE);
			FlushBatchDraw();
#endif __SHOW_ASTAR__

		}
	}
	// 找到终点，生成路径
	if (found) {
		genPath(bestNode, sp.x, sp.y);
	}
	return found;
}

// A*寻路算法实现（原始算法）
bool CAStarFinder::findPathB(POINT sp, POINT ep)
{
	clear();
	// 出发点和终点都不能是墙
	if (mMap->isWall(sp.x, sp.y) || mMap->isWall(ep.x, ep.y)) 
		return false;

	// 相邻8个方向节点，其x,y值的坐标差值，用于使用循环方式遍历
	int dir[8][2] = { {-1, 0}, {1,0}, {0, -1}, {0, 1}, {-1, -1}, {-1, 1}, {1,-1}, {1,1} };

	// 生成出发点节点，并插入mOpen节点集合中
	PathNode* pstart = new PathNode(sp.x, sp.y);
	pstart->mGx = 0;
	pstart->calcHx(ep.x, ep.y);
	mOpen.insert(pstart);

	PathNode* bestNode = NULL;
	bool found = false;
	while (!mOpen.empty()) {
		// 从mOpen中提取最佳节点（因为是有序集合，故就是第一个节点）
		bestNode = *mOpen.begin();

#ifdef __SHOW_ASTAR__
		// 绘制中间过程，调试用
		mMap->drawCell(bestNode->mPathPoint.x, bestNode->mPathPoint.y, YELLOW);
		FlushBatchDraw();
#endif __SHOW_ASTAR__

		// 从mOpen中移除该节点
		mOpen.erase(mOpen.begin());
		// 将该节点加入mClose中（最后用于释放节点）
		mClose.insert(bestNode);

		// 当距离终点为0，抵达目标点，退出循环
		if (isDestNode(bestNode)) {
			found = true;
			break;
		}
		// 采用循环方式试探8个方向是否有路
		for (int i = 0; i < 8; i++) {
			// 得到相邻的坐标点
			int nx = bestNode->mPathPoint.x + dir[i][0];
			int ny = bestNode->mPathPoint.y + dir[i][1];

			// 判定下一节点是否是通路，只允许出发和到达时穿越建筑，中间部分只能沿道路行走
			// 通路 =（道路 || 出发点建筑 || 目的地建筑）
			if (isVisited(nx, ny) ||                                   // 访问过
				(!mMap->isRoad(nx, ny)                                 // 不是道路
				&& mMap->getPixel(nx, ny) != mMap->getPixel(sp.x, sp.y)    // 不是出发点
				&& mMap->getPixel(nx, ny) != mMap->getPixel(ep.x, ep.y)))  // 不是终点
				continue;

			// Gx为从起点到pnext点的步长
			// 前四个点为上下左右，步长为1；后四个点为四个角，步长为√2
			double gx = (i < 4) ? bestNode->mGx + 1 : bestNode->mGx + SQRT2;
			PathNode* node;
			// 此坐标在OpenList中存在
			if ((node = findInList(mOpen, nx, ny)) != NULL) {
				if (gx < node->mGx) {
					node->mGx = gx;
					node->calcHx(ep.x, ep.y);
					node->mParent = bestNode;
				}
			}
			// 此坐标在CloseList中存在
			else if ((node = findInList(mClose, nx, ny)) != NULL) {
				if (gx < node->mGx) {
					node->mGx = gx;
					node->calcHx(ep.x, ep.y);
					node->mParent = bestNode;
				}
			}
			// 在上面两个列表中均不存在
			else {
				// 创建节点
				PathNode* pnext = new PathNode(nx, ny);
				pnext->mParent = bestNode;       // 指定父节点
				// Gx为从起点到pnext点的步长
				if (i < 4)
					pnext->mGx = bestNode->mGx + 1;   
				else
					pnext->mGx = bestNode->mGx + SQRT2; 
				pnext->calcHx(ep.x, ep.y);           // Hx为pnext点到终点的欧氏距离

				// 插入该节点到mOpen集合中
				mOpen.insert(pnext);
#ifdef __SHOW_ASTAR__
				// 绘制中间过程，调试用
				mMap->drawCell(nx, ny, BLUE);
				FlushBatchDraw();
#endif __SHOW_ASTAR__
			}
		}
	}
	// 找到终点，生成路径
	if (found) {
		genPath(bestNode, sp.x, sp.y);
	}
	return found;
}

// 节点是否就是目的地
bool CAStarFinder::isDestNode(PathNode* node)
{
	return node->mHx == 0;
}

// 坐标点是否在列表（集合）中
PathNode* CAStarFinder::findInList(NodeSet list, int x, int y)
{
	NodeSetIt it;
	for (it = list.begin(); it != list.end(); ++it) {
		PathNode* node = (*it);
		if (node->mPathPoint.x == x && node->mPathPoint.y == y) {
			return node;
		}
	}
	return NULL;
}

// 生成路径
// 从终点node开始，逆向遍历到起点
void CAStarFinder::genPath(PathNode* node, int sx, int sy)
{
	mPath.clear();
	while ((node->mPathPoint.x != sx) || (node->mPathPoint.y != sy)) {
		mPath.push_back(node->mPathPoint);
		node = node->mParent;
	}
}

// 返回路径
vector<POINT> CAStarFinder::getPath()
{
	return mPath;
}

// 绘制路径
void CAStarFinder::drawPath()
{
	// 从终点起按照父指针绘制每个点
	for (int i = 0; i < mPath.size(); i++) {
		POINT p = mPath[i];
		mMap->drawCell(p.x, p.y, RED);
		FlushBatchDraw();
	}
}

// 设定点访问（若采用按位存放，则需要进行位运算）
void CAStarFinder::setVisited(int x, int y)
{
	if (x < 0 || x >= mMap->mMaxCol || y < 0 || y >= mMap->mMaxRow)
		return;
	mVisited[y * mMap->mMaxCol + x] = 1;
}

// 判断是否已经访问过
bool CAStarFinder::isVisited(int x, int y)
{
	// 不能越界
	if (x < 0 || x >= mMap->mMaxCol || y < 0 || y >= mMap->mMaxRow)
		return false;
	// 等于道路
	if (mVisited[y * mMap->mMaxCol + x])
		return true;
	// 否则返回0
	return false;
}