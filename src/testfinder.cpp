#include <stdio.h>
#include <conio.h>
#include <easyx.h>
#include <graphics.h>

#include "maze.h"
#include "astarfinder.h"

int main()
{
    initgraph(1280, 800);
    setbkcolor(WHITE);
    setbkmode(TRANSPARENT);
    cleardevice();

    BeginBatchDraw();

    POINT start = { 101, 12 };
    CMazeMap map(L"test.png");
    AStarFinder finder(&map);
    
    ExMessage m;
    while (true) {
        if (peekmessage(&m, EM_MOUSE | EM_KEY)) {
            // 左键单击判断
            if (m.message == WM_LBUTTONDOWN) {
                map.restoreMaze();
                POINT dest = map.transformPoint(m.x, m.y);
                // 找到目标
                if (finder.findPath(dest.x, dest.y, start.x, start.y)) {
                    finder.drawPath();
                    start = dest;

                    map.move(dest);
                }
            }
        }
        FlushBatchDraw();
        Sleep(10);
    }
    EndBatchDraw();
    closegraph();
}
