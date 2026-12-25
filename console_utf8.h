// console_utf8.h
// 作用: 包含此头文件后, 程序启动时自动将控制台代码页切换为 UTF-8
// 用法: 在 main 所在文件顶部加一行 #include "console_utf8.h" 即可
// 原理: Windows 双击 exe 时控制台默认 OEM 代码页 (中文系统为 936/GBK),
//       而源码字符串通常是 UTF-8, 两者不一致导致中文乱码.
//       利用 GCC 的 constructor 属性, 在 main 执行前自动切换到 UTF-8.

#ifndef CONSOLE_UTF8_H
#define CONSOLE_UTF8_H

#ifdef _WIN32
#include <windows.h>

// __attribute__((constructor)) 让此函数在 main() 之前自动执行,
// 这样无需在 main 里手动调用, 也能保证控制台提前切到 UTF-8.
static void __attribute__((constructor)) setup_console_utf8(void) {
    SetConsoleOutputCP(CP_UTF8);   // 输出代码页设为 UTF-8
    SetConsoleCP(CP_UTF8);         // 输入代码页设为 UTF-8
}

#endif // _WIN32

#endif // CONSOLE_UTF8_H
