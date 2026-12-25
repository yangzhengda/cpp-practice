// 贪吃蛇游戏 - 使用 Windows 控制台 API 实现
// 编译: g++ -g -o snake snake.cpp
// 操作: 方向键 / WASD 移动, 空格暂停, Q 退出

#include <windows.h>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <deque>
#include <vector>

// 游戏常量
const int WIDTH = 40;          // 游戏区宽
const int HEIGHT = 20;         // 游戏区高
const int SPEED = 150;         // 初始速度 (毫秒/帧)

// 方向枚举
enum Direction { UP, DOWN, LEFT, RIGHT };

// 坐标点
struct Point {
    int x, y;
};

HANDLE hOut;                   // 输出句柄
HANDLE hIn;                    // 输入句柄
WORD defaultAttr;              // 默认控制台属性

// 设置光标位置
void gotoxy(int x, int y) {
    COORD c = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(hOut, c);
}

// 设置颜色
void setColor(WORD attr) {
    SetConsoleTextAttribute(hOut, attr);
}

// 绘制字符
void drawChar(int x, int y, char ch, WORD attr) {
    gotoxy(x, y);
    setColor(attr);
    putchar(ch);
}

// 处理所有输入 (非阻塞), 更新方向并返回动作标志
// 返回: 0=无, 1=切换暂停, 2=退出
int pollInput(Direction &current, bool paused) {
    INPUT_RECORD rec;
    DWORD cnt;
    while (PeekConsoleInput(hIn, &rec, 1, &cnt) && cnt > 0) {
        ReadConsoleInput(hIn, &rec, 1, &cnt);
        if (rec.EventType != KEY_EVENT || !rec.Event.KeyEvent.bKeyDown) continue;
        WORD vk = rec.Event.KeyEvent.wVirtualKeyCode;
        switch (vk) {
            case 'W': case VK_UP:    if (current != DOWN)  current = UP;    break;
            case 'S': case VK_DOWN:  if (current != UP)    current = DOWN;  break;
            case 'A': case VK_LEFT:  if (current != RIGHT) current = LEFT;  break;
            case 'D': case VK_RIGHT: if (current != LEFT)  current = RIGHT; break;
            case VK_SPACE: return 1;  // 切换暂停
            case 'Q': return 2;        // 退出
        }
    }
    return 0;
}

// 暂停直到按键, 返回虚拟键码
WORD waitKey() {
    FlushConsoleInputBuffer(hIn);
    INPUT_RECORD rec; DWORD cnt;
    while (ReadConsoleInput(hIn, &rec, 1, &cnt)) {
        if (rec.EventType == KEY_EVENT && rec.Event.KeyEvent.bKeyDown)
            return rec.Event.KeyEvent.wVirtualKeyCode;
    }
    return 0;
}

// 绘制边框
void drawBorder() {
    WORD borderAttr = BACKGROUND_BLUE | BACKGROUND_GREEN | BACKGROUND_INTENSITY;
    for (int x = 0; x <= WIDTH + 1; ++x) {
        drawChar(x, 0, ' ', borderAttr);
        drawChar(x, HEIGHT + 1, ' ', borderAttr);
    }
    for (int y = 0; y <= HEIGHT + 1; ++y) {
        drawChar(0, y, ' ', borderAttr);
        drawChar(WIDTH + 1, y, ' ', borderAttr);
    }
}

// 清空游戏区
void clearField() {
    setColor(FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_RED);
    for (int y = 1; y <= HEIGHT; ++y) {
        gotoxy(1, y);
        for (int x = 0; x < WIDTH; ++x) putchar(' ');
    }
}

// 主游戏函数
int main() {
    // 切换控制台输入输出代码页为 UTF-8, 避免中文乱码
    // (双击 exe 或调试器新建的控制台默认是 GBK 936, 与 UTF-8 字面量不匹配)
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // 获取控制台句柄
    hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    hIn = GetStdHandle(STD_INPUT_HANDLE);

    // 设置控制台标题 (宽字符 API, 不受代码页影响)
    SetConsoleTitleW(L"贪吃蛇 - Snake");

    // 隐藏光标
    CONSOLE_CURSOR_INFO ci = { 1, FALSE };
    SetConsoleCursorInfo(hOut, &ci);

    // 启用鼠标输入以避免只有键盘事件时 Peek 返回 0
    DWORD mode;
    GetConsoleMode(hIn, &mode);
    SetConsoleMode(hIn, mode | ENABLE_MOUSE_INPUT);

    srand((unsigned)time(nullptr));

    bool playAgain = true;
    while (playAgain) {
        // 初始化蛇
        std::deque<Point> snake;
        int sx = WIDTH / 2, sy = HEIGHT / 2;
        for (int i = 0; i < 4; ++i) snake.push_back({ sx - i, sy });

        Direction dir = RIGHT;
        Point food = { rand() % WIDTH + 1, rand() % HEIGHT + 1 };
        int score = 0;
        int speed = SPEED;
        bool gameOver = false;
        bool paused = false;
        bool quit = false;

        // 渲染场地
        system("cls");
        drawBorder();
        clearField();

        // 画初始蛇
        for (auto &p : snake)
            drawChar(p.x, p.y, 'O', FOREGROUND_GREEN | FOREGROUND_INTENSITY);

        // 画食物
        drawChar(food.x, food.y, '*', FOREGROUND_RED | FOREGROUND_INTENSITY);

        // 状态栏
        gotoxy(0, HEIGHT + 3);
        printf("得分: %d   速度: %dms   (方向键/WASD 移动  空格暂停  Q 退出)", score, speed);

        // 游戏主循环
        while (!gameOver && !quit) {
            // 处理输入 (暂停时也接受空格恢复)
            int action = pollInput(dir, paused);
            if (action == 1) {
                paused = !paused;
                gotoxy(0, HEIGHT + 4);
                if (paused) {
                    setColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
                    printf("[已暂停 按空格继续]");
                } else {
                    printf("                    ");
                }
                setColor(FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_RED);
            } else if (action == 2) {
                quit = true;
                break;
            }

            Sleep(paused ? 100 : speed);
            if (paused) continue;

            // 计算新头部
            Point head = snake.front();
            switch (dir) {
                case UP:    head.y--; break;
                case DOWN:  head.y++; break;
                case LEFT:  head.x--; break;
                case RIGHT: head.x++; break;
            }

            // 碰墙检测
            if (head.x < 1 || head.x > WIDTH || head.y < 1 || head.y > HEIGHT) {
                gameOver = true;
                break;
            }

            // 撞自身检测 (除尾巴)
            bool hitSelf = false;
            for (size_t i = 0; i < snake.size() - 1; ++i) {
                if (snake[i].x == head.x && snake[i].y == head.y) {
                    hitSelf = true;
                    break;
                }
            }
            if (hitSelf) { gameOver = true; break; }

            // 擦除尾巴
            Point tail = snake.back();
            drawChar(tail.x, tail.y, ' ', FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_GREEN);
            snake.pop_back();

            // 加新头
            snake.push_front(head);
            drawChar(head.x, head.y, 'O', FOREGROUND_GREEN | FOREGROUND_INTENSITY);

            // 吃食物
            if (head.x == food.x && head.y == food.y) {
                score += 10;
                // 蛇身增长: 重新加回尾巴
                snake.push_back(tail);
                drawChar(tail.x, tail.y, 'O', FOREGROUND_GREEN | FOREGROUND_INTENSITY);

                // 加速
                if (speed > 50) speed -= 5;

                // 新食物
                bool ok = false;
                while (!ok) {
                    food.x = rand() % WIDTH + 1;
                    food.y = rand() % HEIGHT + 1;
                    ok = true;
                    for (auto &p : snake) {
                        if (p.x == food.x && p.y == food.y) { ok = false; break; }
                    }
                }
                drawChar(food.x, food.y, '*', FOREGROUND_RED | FOREGROUND_INTENSITY);

                // 更新状态栏
                gotoxy(0, HEIGHT + 3);
                printf("得分: %d   速度: %dms   (方向键/WASD 移动  空格暂停  Q 退出)   ",
                       score, speed);
            }
        }

        // 游戏结束
        gotoxy(0, HEIGHT + 5);
        setColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
        if (quit) printf("已退出. 得分: %d\n", score);
        else      printf("游戏结束! 最终得分: %d\n", score);
        setColor(FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_RED);
        printf("按 R 重新开始, 其他键退出...");

        FlushConsoleInputBuffer(hIn);
        WORD key = waitKey();
        playAgain = (key == 'R');
    }

    // 恢复
    setColor(FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_RED);
    system("cls");
    printf("感谢游玩贪吃蛇!\n");
    return 0;
}
