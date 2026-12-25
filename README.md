# cpp-practice

C/C++ 学习练习项目集合，包含控制台小游戏、算法题解和常用辅助头文件。所有代码均配有详细中文注释，适合作为 C/C++ 入门与算法刷题的参考。

## 项目内容

| 文件 | 语言 | 说明 |
| --- | --- | --- |
| `snake.cpp` | C++ | 基于 Windows 控制台 API 的贪吃蛇小游戏：支持方向键 / WASD 移动、空格暂停、Q 退出，带计分与加速 |
| `group_anagrams.cpp` | C++ | LeetCode 49「字母异位词分组」：排序签名 + 哈希表，`unordered_map<string, vector<string>>` 按排序后的字符串分组 |
| `test.c` | C | LeetCode 1「两数之和」：暴力枚举实现，返回两个下标 |
| `console_utf8.h` | C/C++ | Windows 控制台 UTF-8 辅助头文件：通过 GCC `constructor` 属性在 `main` 前自动切换代码页，解决中文乱码 |
| `.vscode/` | - | VS Code 的编译、调试、C/C++ 智能提示配置 |

## 环境要求

- Windows 10/11
- MinGW-w64（g++ 15.1.0，默认路径 `D:/Software/mingw64`，如路径不同请修改 `.vscode` 中的配置）
- VS Code + C/C++ 扩展（可选，也可直接用命令行编译）

## 编译与运行

在项目根目录打开终端：

```powershell
# 贪吃蛇
g++ -std=c++17 -finput-charset=UTF-8 -fexec-charset=UTF-8 -o snake.exe snake.cpp
.\snake.exe

# 字母异位词分组
g++ -std=c++11 -Wall -o group_anagrams.exe group_anagrams.cpp
.\group_anagrams.exe

# 两数之和
gcc -Wall -o test.exe test.c
.\test.exe
```

> 编译产物 `*.exe` 已通过 `.gitignore` 排除，不会提交到仓库。

## 运行效果

`group_anagrams.exe` 输出示例（组内、组间顺序不影响正确性）：

```text
示例 1: [["bat"],["tan","nat"],["eat","tea","ate"]]
示例 2: [[""]]
示例 3: [["a"]]
```

`snake.cpp` 操作说明：

- `W/A/S/D` 或方向键：控制方向
- 空格：暂停 / 继续
- `Q`：退出游戏

## 学习记录

| 日期 | 内容 |
| --- | --- |
| 2026-12-25 | 初始提交：整理贪吃蛇、字母异位词分组、两数之和练习代码，补充 `console_utf8.h` 与 VS Code 工程配置，添加 README 说明 |
