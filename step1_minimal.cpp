// ============================================================
//  五子棋 · Step 1：EasyX 最小可运行框架
// ------------------------------------------------------------
//  目标：用最短的代码跑通三件事
//    1) 创建绘图窗口            initgraph
//    2) 循环画棋盘线            line / 双层 for
//    3) 用 GetMouseMsg 接鼠标   GetMouseMsg
//
//  运行环境：Visual Studio 2019/2022 + EasyX 2023大暑版 / 26.x
//  使用步骤：新建“控制台应用（空项目）”
//            -> 添加本 .cpp 文件（注意不是 .c）
//            -> 按 F5 运行
//
//  说明：GetMouseMsg 是很多人教程里的“经典写法”，新版 EasyX 把它
//        放在 graphics.h 里作为兼容 API（截至 26.10.25 仍可用）。
//        它一次只取一条鼠标消息，没有消息就停在原地等待，所以本
//        文件适合“点一下、画一下”的入门练习。完整项目需要同时处理
//        键盘、持续刷新画面，请看 step2 的 peekmessage 循环。
// ============================================================

#define _CRT_SECURE_NO_WARNINGS
#include <graphics.h>
#include <tchar.h>

// ============================================================
// 一、尺寸配置：所有坐标都由这几个数算出来
//    改 CELL 可以整体缩放棋盘，改 MARGIN 可以改边距
// ============================================================
const int BOARD_SIZE = 15;                        // 15 路（15 条横线 × 15 条竖线）
const int CELL = 40;                              // 每格 40 像素
const int MARGIN = 40;                            // 棋盘线到窗口边缘的距离
const int BOARD_PIXELS = (BOARD_SIZE - 1) * CELL; // 棋盘线总长：560
const int BOARD_LEFT = MARGIN;
const int BOARD_TOP = MARGIN;
const int BOARD_RIGHT = BOARD_LEFT + BOARD_PIXELS;   // 600
const int BOARD_BOTTOM = BOARD_TOP + BOARD_PIXELS;   // 600
const int WINDOW_W = BOARD_RIGHT + MARGIN;           // 窗口宽 640
const int STATUS_TOP = BOARD_BOTTOM + 20;            // 状态栏起点 620
const int WINDOW_H = STATUS_TOP + 80;                // 窗口高 700

// 配色（RGB 宏的参数顺序是 红, 绿, 蓝）
const COLORREF COLOR_WINDOW_BG = RGB(45, 43, 41);      // 窗口底色
const COLORREF COLOR_BOARD_BG = RGB(236, 196, 128);    // 棋盘木色
const COLORREF COLOR_LINE = RGB(94, 62, 30);           // 棋盘线
const COLORREF COLOR_STATUS_BG = RGB(33, 31, 29);      // 状态栏底色
const COLORREF COLOR_STATUS_LINE = RGB(88, 80, 72);    // 状态栏分割线
const COLORREF COLOR_STATUS_TEXT = RGB(244, 239, 230); // 状态栏文字

// 行列号 -> 屏幕像素坐标
int screenX(int col) { return BOARD_LEFT + col * CELL; }
int screenY(int row) { return BOARD_TOP + row * CELL; }

// ============================================================
// 二、画棋盘：清屏 -> 画底板 -> 双层 for 画 15 横 15 竖
// ============================================================
void drawBoard()
{
    setbkcolor(COLOR_WINDOW_BG);
    cleardevice(); // 清屏。EasyX 不会自动清屏，每次重画都要自己来

    // 1) 木色底板（比线框大一圈，形成边框效果）
    setfillcolor(COLOR_BOARD_BG);
    solidrectangle(BOARD_LEFT - 16, BOARD_TOP - 16,
                   BOARD_RIGHT + 16, BOARD_BOTTOM + 16);

    // 2) 横线 + 竖线：这就是“画线循环”
    setlinecolor(COLOR_LINE);
    setlinestyle(PS_SOLID, 1); // 实线、线宽 1 像素
    for (int i = 0; i < BOARD_SIZE; ++i)
    {
        line(BOARD_LEFT, screenY(i), BOARD_RIGHT, screenY(i)); // 第 i 条横线
        line(screenX(i), BOARD_TOP, screenX(i), BOARD_BOTTOM); // 第 i 条竖线
    }

    // 3) 外框加粗，让棋盘边界更清楚
    setlinestyle(PS_SOLID, 2);
    rectangle(BOARD_LEFT, BOARD_TOP, BOARD_RIGHT, BOARD_BOTTOM);
    setlinestyle(PS_SOLID, 1); // 恢复线宽，免得影响后面的圆

    // 4) 五个星位：四角星 + 天元
    const int stars[5][2] = { {3, 3}, {3, 11}, {11, 3}, {11, 11}, {7, 7} }; // {行, 列}
    setfillcolor(COLOR_LINE);
    for (int i = 0; i < 5; ++i)
        solidcircle(screenX(stars[i][1]), screenY(stars[i][0]), 4);
}

// ============================================================
// 三、画状态栏：把提示文字居中显示
// ============================================================
void drawStatus(const TCHAR* text)
{
    // 先覆盖状态栏区域，避免新旧文字叠在一起
    setfillcolor(COLOR_STATUS_BG);
    solidrectangle(0, STATUS_TOP, WINDOW_W - 1, WINDOW_H - 1);
    setlinecolor(COLOR_STATUS_LINE);
    setlinestyle(PS_SOLID, 1);
    line(0, STATUS_TOP, WINDOW_W, STATUS_TOP);

    settextstyle(20, 0, _T("微软雅黑")); // 字号 20、宽度自适应、字体：微软雅黑
    settextcolor(COLOR_STATUS_TEXT);
    int textW = textwidth(text); // 文字宽度，用来水平居中
    int textH = textheight(text);
    outtextxy((WINDOW_W - textW) / 2,
              STATUS_TOP + (WINDOW_H - STATUS_TOP - textH) / 2, text);
}

// ============================================================
// 四、主函数：先画一次，然后进入“等鼠标 -> 处理 -> 再画”的循环
// ============================================================
int main()
{
    initgraph(WINDOW_W, WINDOW_H); // 1) 创建绘图窗口
    SetWindowText(GetHWnd(), _T("EasyX Step1 · 最小框架"));
    setbkmode(TRANSPARENT);        // 文字背景透明，避免文字后面带色块

    drawBoard();                   // 2) 先画静态棋盘（只画一次）
    drawStatus(_T("左键点击棋盘：显示行列号；右键清空重画；关闭窗口退出"));

    // 3) 消息循环：GetMouseMsg 会阻塞等待，直到有鼠标消息才返回
    while (true)
    {
        MOUSEMSG msg = GetMouseMsg(); // 没有鼠标消息时，程序停在这一行

        if (msg.uMsg == WM_LBUTTONDOWN) // 左键按下
        {
            // 屏幕坐标 -> 最近交叉点的行列号（四舍五入）
            int col = (msg.x - BOARD_LEFT + CELL / 2) / CELL;
            int row = (msg.y - BOARD_TOP + CELL / 2) / CELL;

            // 先判断鼠标是否落在“棋盘外扩半格”的范围内，
            // 否则负坐标做整数除法会算错（C 语言除法是向 0 截断的）
            bool onBoard = !(msg.x < BOARD_LEFT - CELL / 2 || msg.x > BOARD_RIGHT + CELL / 2 ||
                             msg.y < BOARD_TOP - CELL / 2 || msg.y > BOARD_BOTTOM + CELL / 2 ||
                             row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE);

            if (!onBoard)
            {
                drawStatus(_T("点在棋盘外面了：请点在交叉点附近再试"));
                continue;
            }

            // 整块棋盘重画一次，把上次的红圈擦掉
            // 真实游戏也是这个套路：改数据 -> 整帧重绘（见 step2）
            drawBoard();

            // 在交叉点上画个红圈，证明“鼠标坐标 -> 棋盘坐标”换算正确
            setlinecolor(RGB(220, 60, 60));
            setlinestyle(PS_SOLID, 2);
            circle(screenX(col), screenY(row), 12);
            setlinestyle(PS_SOLID, 1);

            // 用 Windows 的 wsprintf 把坐标拼成字符串。
            // 它根据工程字符集自动选 A/W 版本，VS 和 MinGW 下都能用；
            // 缓冲区 128 个 TCHAR 足够放这一行提示。
            TCHAR text[128];
            wsprintf(text, _T("最近点击：第 %d 行，第 %d 列（鼠标坐标 %d, %d）"),
                     row + 1, col + 1, msg.x, msg.y);
            drawStatus(text);
        }
        else if (msg.uMsg == WM_RBUTTONDOWN) // 右键按下：清空重画
        {
            drawBoard();
            drawStatus(_T("已清空。左键继续点击；关闭窗口结束程序"));
        }
    }

    return 0; // 实际到不了这里：点窗口右上角关闭按钮会结束程序
}
