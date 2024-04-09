#pragma once
#include <graphics.h>
#include <stdio.h>
#include <string>
#include <vector>
#include <fstream>
using namespace std;

int readCSV(const WCHAR* filename, vector<vector<wstring>>& data);
#define Point2Addr(x,y,w) ((w)*(y)+(x))

// 使用显存操作绘制对象
// 以左上角颜色为透明色，坐标为图形对象的中心点
void putImageMask(IMAGE& obj, int px, int py);

void putImageMaskAlpha(IMAGE& obj, int px, int py, byte alpha);

//根据透明度绘图
void putImageAlpha(int x, int y, IMAGE* srcimg, IMAGE* dstimg = NULL);

void fillRectangleAlpha(int left, int top, int right, int bottom, byte alpha, IMAGE* dstimg = NULL);