int main()
{
    initgraph(WINDOW_W, WINDOW_H);
    SetWindowText(GetHWnd(), _T("EasyX 五子棋 · 小组样板"));
    setbkmode(TRANSPARENT); // 文字背景透明
    BeginBatchDraw();       // 开启双缓冲，配合 redraw() 里的 FlushBatchDraw 防闪屏
    Game game;
    initGame(game);
    bool running = true;
    ExMessage msg;
    while (running)
    {
        // ---- 1. 取出本帧已经发生的所有消息（不阻塞） ----
        while (peekmessage(&msg, EX_MOUSE | EX_KEY))
        {
            switch (msg.message)
            {
            case WM_MOUSEMOVE:
            {
                // 鼠标移动：更新悬停位置，下一帧会在交叉点画空心圆
                GridPos p = screenToGrid(msg.x, msg.y);
                game.hoverRow = p.row;
                game.hoverCol = p.col;
                break;
            }
            case WM_LBUTTONDOWN:
            {
                GridPos p = screenToGrid(msg.x, msg.y);
                if (p.row >= 0)
                    tryPlace(game, p.row, p.col);
                break;
            }
            case WM_KEYDOWN:
                if (msg.vkcode == VK_ESCAPE)
                    running = false; // Esc 退出
                else if (msg.vkcode == 'R')
                    initGame(game); // R 重新开始
                break;
            default:
                break;
            }
        }
        // ---- 2. 改完状态后重绘一整帧 ----
        redraw(game);
        // ---- 3. 限速：约 60 帧/秒，别让 CPU 空转 ----
        Sleep(16);
    }
    EndBatchDraw();
    closegraph();
    return 0;
}