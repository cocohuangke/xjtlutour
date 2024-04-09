#include "tools.h"
using namespace std;

// CSV文件读取工具函数 --------------------------
// 处理一行，结果填入cells[]中
int handleCSVLine(wstring& line, vector<wstring>& cells)
{
	size_t i = 0;
	while (i < line.size()) {
		if (line[i] == '"') {    //有引号
			wstring buffer;
			while (++i < line.size()) {
				if (line[i] == '"') {
					if (i + 1 == line.size() || line[i + 1] == ',') {
						cells.push_back(buffer);
						i += 2;
						break;//正确结束
					}
					else if (line[i + 1] == '"') {
						buffer.push_back('"');
						i += 1;
					}
					else {
						return -1;//非法格式
					}
				}
				else {
					buffer.push_back(line[i]);
				}
			}
			if (i == line.size()) {
				return 1;        //含有换行符
			}
		}
		else {
			size_t i2 = line.find(',', i);
			if (i2 != wstring::npos) {
				cells.emplace_back(line.substr(i, i2 - i));
				i = i2 + 1;
			}
			if (i2 == wstring::npos || i == line.size()) {
				cells.emplace_back(line.substr(i));
				i = line.size();
			}
		}
	}
	return 0;
}

// 读取CSV文件至二维向量中data[row][col]中
// @filename为CSV文件
// @data为输出的二维数据表格
int readCSV(const WCHAR* filename, vector<vector<wstring>>& data)
{
	wstring line;
	vector<wstring> lines;

	// 打开文件
	wifstream dbfile(filename);
	dbfile.imbue(std::locale(""));
	if (!dbfile.is_open()) {
		MessageBox(NULL, L"数据文件丢失！", L"错误", MB_ICONEXCLAMATION | MB_SYSTEMMODAL);
		return -1;
	}

	// 将全部文件逐行读入lines中
	while (getline(dbfile, line)) {
		lines.push_back(line);
	}
	dbfile.close();

	int ret = 0;
	for (size_t i = 0; i < lines.size(); i++) {
		if (ret == 0) {
			line = lines[i];
		}
		else {
			line += L"\r\n" + lines[i];
		}
		vector<wstring> cells;
		ret = handleCSVLine(line, cells);
		if (ret == -1) {
			return -1;
		}
		else if (ret == 0) {
			data.emplace_back(std::move(cells));
		}
	}
	return 0;
}


#define Point2Addr(x,y,w) ((w)*(y)+(x))

// 使用显存操作绘制对象
// 以左上角颜色为透明色，坐标为图形对象的中心点
void putImageMask(IMAGE& obj, int px, int py)
{
	int ww = getwidth();
	int wh = getheight();
	int ow = obj.getwidth();
	int oh = obj.getheight();
	// 包围盒检测，判断图片是否在视窗范围之内
	if (px + ow / 2 < 0 || px - ow / 2 > ww || py + oh / 2 < 0 || py - ow / 2 > wh) return;

	// 取屏幕窗口显存地址
	DWORD* winBuf = GetImageBuffer();
	// 取对象显存地址
	DWORD* objBuf = GetImageBuffer(&obj);

	// 将左上角颜色作为透明色
	COLORREF mask = objBuf[0] & 0x00ffffff; // 0x00ff00

	int x, y;
	for (int i = 0; i < ow; i++) {
		for (int j = 0; j < oh; j++) {
			// 检测是否为透明色
			if ((objBuf[Point2Addr(i, j, ow)] & 0x00FFFFFF) == mask) continue;
			x = px + i - ow / 2;
			y = py + j - oh / 2;
			// 绘制的像素点超出了屏幕范围
			if (x < 0 || y < 0 || x >= ww || y >= wh) continue;
			winBuf[Point2Addr(x, y, ww)] = objBuf[Point2Addr(i, j, ow)]; // 操作显存
		}
	}
}

// 使用显存操作绘制对象
// 以左上角颜色为透明色，坐标为图形对象的中心点
void putImageMaskAlpha(IMAGE& obj, int px, int py, byte alpha)
{
	// 完全不透明，直接退出
	if (alpha == 0) return;
	int ww = getwidth();
	int wh = getheight();
	int ow = obj.getwidth();
	int oh = obj.getheight();
	// 包围盒检测，判断图片是否在视窗范围之内
	if (px + ow / 2 < 0 || px - ow / 2 > ww || py + oh / 2 < 0 || py - ow / 2 > wh) return;

	// 取屏幕窗口显存地址
	DWORD* winBuf = GetImageBuffer();
	// 取对象显存地址
	DWORD* objBuf = GetImageBuffer(&obj);

	// 将左上角颜色作为透明色
	COLORREF mask = objBuf[0] & 0x00ffffff; // 0x00ff00

	int x, y;
	for (int i = 0; i < ow; i++) {
		for (int j = 0; j < oh; j++) {
			// 检测是否为透明色
			if ((objBuf[Point2Addr(i, j, ow)] & 0x00FFFFFF) == mask) continue;
			x = px + i - ow / 2;
			y = py + j - oh / 2;
			// 绘制的像素点超出了屏幕范围
			if (x < 0 || y < 0 || x >= ww || y >= wh) continue;
			// 透明度100%，直接输出原图
			if (alpha == 255)
				winBuf[Point2Addr(x, y, ww)] = objBuf[Point2Addr(i, j, ow)]; // 操作显存
			else {
				DWORD objcolor = objBuf[Point2Addr(i, j, ow)];
				DWORD wincolor = winBuf[Point2Addr(x, y, ww)];
				winBuf[Point2Addr(x, y, ww)] = RGB(
					(byte)((GetRValue(objcolor) * alpha + GetRValue(wincolor) * (255 - alpha)) / 255.0),
					(byte)((GetGValue(objcolor) * alpha + GetGValue(wincolor) * (255 - alpha)) / 255.0),
					(byte)((GetBValue(objcolor) * alpha + GetBValue(wincolor) * (255 - alpha)) / 255.0));
			}
		}
	}
}

// 输出自带透明度alpha值的图片如PNG
void putImageAlpha(int x, int y, IMAGE* srcimg, IMAGE* dstimg)
{
	// 变量初始化
	DWORD* dst = GetImageBuffer(dstimg);
	DWORD* src = GetImageBuffer(srcimg);
	int src_width = srcimg->getwidth();
	int src_height = srcimg->getheight();
	int dst_width = (dstimg == NULL ? getwidth() : dstimg->getwidth());
	int dst_height = (dstimg == NULL ? getheight() : dstimg->getheight());

	// 计算贴图的实际长宽
	int iwidth = (x + src_width > dst_width) ? dst_width - x : src_width;		// 处理超出右边界
	int iheight = (y + src_height > dst_height) ? dst_height - y : src_height;	// 处理超出下边界
	if (x < 0) { src += -x;				iwidth -= -x;	x = 0; }				// 处理超出左边界
	if (y < 0) { src += src_width * -y;	iheight -= -y;	y = 0; }				// 处理超出上边界

	// 修正贴图起始位置
	dst += dst_width * y + x;
	// 实现透明贴图
	for (int iy = 0; iy < iheight; ++iy) {
		for (int i = 0; i < iwidth; ++i) {
			int alpha = ((src[i] & 0xff000000) >> 24);//获取阿尔法值
			//假如是完全透明就不处理
			if (alpha != 0) {
				//假如完全不透明则直接拷贝
				if (alpha == 255)
					dst[i] = src[i];
				//真正需要阿尔法混合计算的图像边界才进行混合
				else
					dst[i] = RGB(
						(byte)((GetRValue(src[i]) * alpha + GetRValue(dst[i]) * (255 - alpha)) / 255.0),
						(byte)((GetGValue(src[i]) * alpha + GetGValue(dst[i]) * (255 - alpha)) / 255.0),
						(byte)((GetBValue(src[i]) * alpha + GetBValue(dst[i]) * (255 - alpha)) / 255.0));
			}
		}
		dst += dst_width;
		src += src_width;
	}
}

// 绘制透明矩形
void fillRectangleAlpha(int left, int top, int right, int bottom, byte alpha, IMAGE* dstimg)
{
	// 变量初始化
	DWORD* dst = GetImageBuffer(dstimg);
	int dst_width = (dstimg == NULL ? getwidth() : dstimg->getwidth());
	int dst_height = (dstimg == NULL ? getheight() : dstimg->getheight());

	// 修正贴图起始位置
	dst += dst_width * top + left;
	COLORREF c = BGR(getfillcolor());
	// 实现透明贴图
	for (int iy = 0; iy < bottom - top; ++iy) {
		for (int i = 0; i < right - left; ++i) {
			//假如是完全透明就不处理
			if (alpha != 0) {
				//假如完全不透明则直接拷贝
				if (alpha == 255)
					dst[i] = c;
				//真正需要阿尔法混合计算的图像边界才进行混合
				else
					dst[i] = RGB(
						(byte)((GetRValue(c) * alpha + GetRValue(dst[i]) * (255 - alpha)) / 255.0),
						(byte)((GetGValue(c) * alpha + GetGValue(dst[i]) * (255 - alpha)) / 255.0),
						(byte)((GetBValue(c) * alpha + GetBValue(dst[i]) * (255 - alpha)) / 255.0));
			}
		}
		dst += dst_width;
	}
}
