#pragma once
#include <graphics.h>
#include <string>
#include <vector>
// ²¥·Å MP3 ËùÐè
#include <mmsystem.h>
#pragma comment(lib,"Winmm.lib")
using namespace std;

class CSound {
public:
    void initSound(wstring filename, wstring alias);

    void playSound(wstring alias, bool repeat=false, int volume=100);

    void stopSound(wstring alias);

    void pauseSound(wstring alias);

    void closeSound(wstring alias);
};
