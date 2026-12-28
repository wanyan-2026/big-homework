define _CRT_SECURE_NO_WARNINGS
#include <graphics.h>
#include <tchar.h>
// ============================================================
// 【模块 1】配置区
//   所有“魔法数字”集中在这里：改棋盘大小、格子大小、配色，只改这一段
// ============================================================
const int BOARD_SIZE = 15;                        // 15 路棋盘
const int CELL = 40;                              // 每格 40 像素
const int MARGIN = 40;                            // 棋盘线到窗口边缘的距离
const int BOARD_PIXELS = (BOARD_SIZE - 1) * CELL; // 棋盘线总长：560
const int BOARD_LEFT = MARGIN;
const int BOARD_TOP = MARGIN;
const int BOARD_RIGHT = BOARD_LEFT + BOARD_PIXELS;  // 600
const int BOARD_BOTTOM = BOARD_TOP + BOARD_PIXELS;  // 600
const int BOARD_PAD = 12;                           // 木底板比线框外扩的像素
const int WINDOW_W = BOARD_RIGHT + MARGIN;          // 窗口宽 640
const int STATUS_TOP = BOARD_BOTTOM + 20;           // 状态栏起点 620
const int WINDOW_H = STATUS_TOP + 80;               // 窗口高 700
const int STONE_R = CELL * 2 / 5;                   // 棋子半径 16
const int WIN_COUNT = 5;                            // 五连获胜
// 棋子状态。注意不要用 BLACK / WHITE 当变量名：
// EasyX 头文件里已经把它们定义成颜色常量了，重名会踩坑
const int STONE_EMPTY = 0;
const int STONE_BLACK = 1;
const int STONE_WHITE = 2;
// 配色（RGB 宏的参数顺序是 红, 绿, 蓝）
const COLORREF COLOR_WINDOW_BG = RGB(45, 43, 41);       // 窗口底色
const COLORREF COLOR_SHADOW = RGB(24, 23, 22);          // 棋盘阴影
const COLORREF COLOR_BOARD_BG = RGB(236, 196, 128);     // 棋盘木色
const COLORREF COLOR_BOARD_EDGE = RGB(160, 112, 58);    // 木底板边框
const COLORREF COLOR_LINE = RGB(94, 62, 30);            // 棋盘线/星位
const COLORREF COLOR_BLACK_STONE = RGB(34, 32, 30);     // 黑子
const COLORREF COLOR_BLACK_EDGE = RGB(16, 15, 14);      // 黑子边框
const COLORREF COLOR_WHITE_STONE = RGB(250, 248, 242);  // 白子
const COLORREF COLOR_WHITE_EDGE = RGB(140, 120, 95);    // 白子边框
const COLORREF COLOR_LAST_MOVE = RGB(225, 70, 65);      // 最后一手标记
const COLORREF COLOR_STATUS_BG = RGB(33, 31, 29);       // 状态栏底色
const COLORREF COLOR_STATUS_LINE = RGB(88, 80, 72);     // 状态栏分割线
const COLORREF COLOR_STATUS_TEXT = RGB(244, 239, 230);  // 状态栏主文字
const COLORREF COLOR_STATUS_HINT = RGB(150, 144, 136);  // 状态栏提示文字
#endif
