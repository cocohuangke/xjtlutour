#include "sprite.h"
#include "tools.h"

// CSprite类 ----------------------
void CSprite::init(WCHAR* filename, POINT birthpos)
{
	loadimage(&mImage, filename);

	mBirthPos = birthpos;
	setPos(mBirthPos);
	mSpeed = 0;
};

void CSprite::reset()
{
	mSpeed = 0;
	setPos(mBirthPos);
}

void  CSprite::setPos(int x, int y)
{
	mx = x;
	my = y;
}

void CSprite::setPos(POINT p)
{
	setPos(p.x, p.y);
}

POINT CSprite::getPos()
{
	return { mx, my };
}

void CSprite::setFlicker()
{
	mAlpha = 0;
}

void CSprite::draw(CMazeMap& map)
{
	POINT p = map.toScreenPoint(mx, my);
	//putImageMask(mImage, p.x, p.y);
	// 当mFlicker小于255时，透明度逐渐降低
	if (mAlpha < 255) {
		// alpha值会最终会回到255
		mAlpha += 5;
	}
	putImageMaskAlpha(mImage, p.x, p.y, mAlpha);
}

bool CSprite::autoGo()
{
	if (mSpeed > 0 && mStep >= 0 && mStep < mPath.size()) {
		setPos(mPath[mStep]);
		mStep++;
	}
	// 到达终点
	if (mPath.size() > 0 && mStep == mPath.size()) {
		mStep = -1;
		mSpeed = 0;
		return true;
	}
	return false;
};


RECT CSprite::getRect()
{
	int width = mImage.getwidth();
	int height = mImage.getheight();
	int left = mx * mMap->mCellSize - width / 2;
	int top = my * mMap->mCellSize - height / 2;
	return { left, top, left + width, top + height };
}

RECT CSprite::getIntersectRect(RECT A, RECT B)
{
	int top = max(A.top, B.top);
	int left = max(A.left, B.left);
	int right = min(A.right, B.right);
	int bottom = min(A.bottom, B.bottom);
	return { left, top, right, bottom };
}

bool CSprite::isHit(CSprite& sa)
{
	RECT ar = sa.getRect();
	RECT br = getRect();
	// 计算两个矩形的交叠矩形
	RECT inter = getIntersectRect(ar, br);
	// 如果矩形不重叠
	if (inter.left >= inter.right || inter.top >= inter.bottom)
		return false;
	DWORD* buffA = GetImageBuffer(&sa.mImage);
	DWORD* buffB = GetImageBuffer(&mImage);
	DWORD amask = buffA[0];
	DWORD bmask = buffB[0];

	// 遍历交叠矩形的像素点
	for (int x = inter.left; x < inter.right; x++) {
		for (int y = inter.top; y < inter.bottom; y++) {
			// 注意：Image本身没有position，因此要用相对位置
			COLORREF colorA = buffA[(y - ar.top) * (ar.right - ar.left) + (x - ar.left)];
			COLORREF colorB = buffB[(y - br.top) * (br.right - br.left) + (x - br.left)];
			// 如果该点两个sprite都非掩码，即为重叠，碰撞成立
			if (colorA != amask && colorB != bmask) {
				return true;
			}
		}
	}
	return false;
}

// CPlayer -----------------
void CPlayer::startGoto(POINT endp)
{
	// 找到路径，参数中鼠标坐标需转换为迷宫坐标
	if (mFinder->findPath(mMap->toMazePoint(endp.x, endp.y), getPos())) {
		mFinder->drawPath();
		mPath = mFinder->getPath();    // 拷贝赋值
		mSpeed = 4;
		mStep = 0;
	}
}

void CPlayer::updateScore(int score)
{
	mScore += score;
};

void CNPChar::loadPath(wstring filename)
{
	// 将所有行处理为data[][]结果集中
	vector<vector<wstring>> data;
	readCSV(filename.c_str(), data);

	if (data.size() <= 0) return;
	wstring start = data[0][0];
	// 将data[][]结果转换为
	for (int i = 1; i < data.size(); i++) {
		// 取一行数据
		wstring end = data[i][0];
		// 采用字符串对照表会好一些
		DWORD key1 = Building[start];
		DWORD key2 = Building[end];
		appendPath(mMap->findBuilding(key1), mMap->findBuilding(key2));
		start = end;
	}
};
void CNPChar::appendPath(POINT startp, POINT endp)
{
	if (mFinder->findPath(endp, startp)) {
		mRoutes.push_back(mFinder->getPath());
	}
};

bool CNPChar::autoGo()
{
	if (CSprite::autoGo()) {
		mRouteIdx = (mRouteIdx == mRoutes.size() - 1) ? 0 : mRouteIdx + 1;
		mPath = mRoutes[mRouteIdx];
		//reverse(mPath.begin(), mPath.end());
		mStep = 0;
		mSpeed = 1;
		return true;
	}
	return false;
};

void CNPChar::startGo()
{
	if (mRoutes.size() > 0) {
		mRouteIdx = 0;
		mPath = mRoutes[mRouteIdx];
		mSpeed = 4;
		mStep = 0;
	}
}