#include "sound.h"


void CSound::initSound(wstring filename, wstring alias)
{
    mciSendString((L"open " + filename + L" alias " + alias).c_str(), NULL, 0, NULL);
}

void CSound::playSound(wstring alias, bool repeat, int volume)
{
    WCHAR status[128] = { NULL };
    mciSendString((L"status " + alias + L" mode").c_str(), status, 128, 0);
    if (wstring(status) == L"playing") return;

    mciSendString((L"setaudio " + alias + L" volume to " + to_wstring(volume)).c_str(), NULL, 0, NULL);
    if (repeat)
        mciSendString((L"play " + alias + L" repeat").c_str(), NULL, 0, NULL);
    else
        mciSendString((L"play " + alias + L" from 0").c_str(), NULL, 0, NULL);
}

void CSound::stopSound(wstring alias)
{
    mciSendString((L"stop " + alias).c_str(), NULL, 0, NULL);	// Õ£÷π≤¢πÿ±’“Ù¿÷
}

void CSound::pauseSound(wstring alias)
{
    mciSendString((L"pause " + alias).c_str(), NULL, 0, NULL);	// Õ£÷π≤¢πÿ±’“Ù¿÷
}

void CSound::closeSound(wstring alias)
{
    mciSendString((L"close " + alias).c_str(), NULL, 0, NULL);
}