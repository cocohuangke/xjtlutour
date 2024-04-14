#pragma once
#include <graphics.h>
#include <string>
#include <vector>
#include "tools.h"
using namespace std;

struct Task {
    int level;
    int num;
    wstring name;
    DWORD key;
    int mScore;
//    wstring awardMessage;
    bool isAccomplished;
};

class CMissionManager {
private:
    vector<vector<Task>> mMissions;
    bool mShow = false;
    int mLevel = 0;
    IMAGE mBkGround;
    RECT mWinR = { NULL };
public:
    // 初始化加载任务文件
    void init(wstring filename, wstring bkground);
    void draw();
    // 判断任务是否完成
    int checkMission(DWORD key);
    bool isLevelCompleted(int level);
};