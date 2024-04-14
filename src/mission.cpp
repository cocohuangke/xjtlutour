#include "mission.h"
#include "maze.h"

// 初始化加载任务文件
void CMissionManager::init(wstring filename, wstring bkground)
{
    // 将所有行处理为data[][]结果集中
    vector<vector<wstring>> data;
    readCSV(filename.c_str(), data);

    int levelno = 1;
    vector<Task> missionList;
    // 将data[][]结果转换为map[colorkey:scene]格式
    for (int i = 0; i < data.size(); i++) {
        // 取一行数据
        vector<wstring> rec = data[i];
        // 第一列为16进制（字符型）颜色值，转换为DWORD作为map的key值
        int level = stoi(rec[0]);
        int num = stoi(rec[1]);
        // 采用16进制颜色值，不太方便
//        DWORD key = stoul(rec[3], 0, 16);
        // 采用字符串对照表会好一些
        DWORD key = Building[rec[3]];
        int score = stoi(rec[4]);

        if (level > levelno) {
            mMissions.emplace_back(std::move(missionList));
            missionList.clear();
            levelno++;
        }
        missionList.push_back({ level, num, rec[2], key, score });
    }
    if (missionList.size() > 0) mMissions.emplace_back(missionList);

    mWinR = { 1000, 50, 1260, 500 };
    loadimage(&mBkGround, bkground.c_str(), mWinR.right - mWinR.left, mWinR.bottom - mWinR.top);
    mShow = true;
};

void CMissionManager::draw()
{
    if (!mShow) return;
    setfillcolor(RED);

    //fillRectangleAlpha(mWinR.left, mWinR.top, mWinR.right, mWinR.bottom, 142); 

    putImageAlpha(mWinR.left, mWinR.top, &mBkGround);
    //putimage(mWinR.left + 20, mWinR.top + 20, &mRoomPic);


    settextcolor(YELLOW);
    settextstyle(28, 0, L"微软雅黑");

    if (mLevel >= mMissions.size()) {
        outtextxy(mWinR.left + 40, mWinR.top + 40, L"恭喜完成所有任务！");
    }
    else {
        outtextxy(mWinR.left + 40, mWinR.top + 40, (L"第" + to_wstring(mLevel+1) + L"关任务：").c_str());
        vector<Task>& mlist = mMissions[mLevel];
        int fsize = 24;
        settextcolor(WHITE);
        settextstyle(fsize, 0, L"微软雅黑");
        for (int i = 0; i < mlist.size(); i++) {
            Task& m = mlist[i];
            wstring done = (m.isAccomplished) ? L"√" : L"×";
            outtextxy(mWinR.left + 40, (int)(mWinR.top + 80 + i * fsize * 1.4), (done + mlist[i].name).c_str());
        }
    }
};

// 判断任务是否完成
int CMissionManager::checkMission(DWORD key)
{
    int result = 0;
    if (mLevel >= mMissions.size()) return 0;
    vector<Task>& mlist = mMissions[mLevel];
    for (int i = 0; i < mlist.size(); i++) {
        Task& m = mlist[i];
        if (m.key == BGR(key) && !m.isAccomplished) {
            m.isAccomplished = true;
            mShow = true;
            result = m.mScore;
            break;
        }
    }
    if (isLevelCompleted(mLevel))
        mLevel++;
    return result;
};


bool CMissionManager::isLevelCompleted(int level) 
{
    if (level >= mMissions.size()) 
        return false;
    vector<Task>& mlist = mMissions[level];
    bool leveldone = true;
    for (int i = 0; i < mlist.size(); i++) {
        Task& task = mlist[i];
        leveldone &= task.isAccomplished;
    }
    return leveldone;
};
