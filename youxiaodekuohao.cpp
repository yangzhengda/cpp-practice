/*
 * LeetCode 20. 有效的括号
 * 难度：简单
 *
 * 题目：
 * 给定一个只包括 '('，')'，'{'，'}'，'['，']' 的字符串 s，
 * 判断字符串是否有效。
 *
 * 有效字符串需满足：
 * 1. 左括号必须用相同类型的右括号闭合。
 * 2. 左括号必须以正确的顺序闭合。
 * 3. 每个右括号都有一个对应的相同类型的左括号。
 *
 * 示例 1：
 * 输入：s = "()"
 * 输出：true
 *
 * 示例 2：
 * 输入：s = "()[]{}"
 * 输出：true
 *
 * 示例 3：
 * 输入：s = "(]"
 * 输出：false
 */
#include <string>
#include <unordered_map>
#include <stack>
#include <iostream>
using namespace std;
class Solution {                     // LeetCode 要求的类，算法写在这个类里
public:                              // public 表示下面的函数可以被外部调用
    bool isValid(string s) {         // 定义函数 isValid，输入字符串 s，返回 bool：true 有效，false 无效
        int n = s.size();            // 取字符串长度，s.size() 返回长度，赋给 int n
        if (n % 2 == 1) {            // 如果长度是奇数
            return false;            // 奇数个括号不可能完全两两配对，直接无效
        }

        unordered_map<char, char> pairs = {  // 定义一个“哈希表”，保存右括号到左括号的映射
            {')', '('},              // 键 ')' 对应值 '('
            {']', '['},              // 键 ']' 对应值 '['
            {'}', '{'}               // 键 '}' 对应值 '{'
        };

        stack<char> stk;             // 定义一个字符栈，用来存左括号
        for (char ch: s) {           // 范围 for 循环：依次取出字符串 s 中的每个字符，赋给 ch
            if (pairs.count(ch)) {   // 判断 ch 是否是 pairs 的键，也就是 ch 是否是右括号
                if (stk.empty() || stk.top() != pairs[ch]) { // 如果栈空，或栈顶不是当前右括号对应的左括号
                    return false;    // 说明不匹配，返回 false
                }
                stk.pop();           // 匹配成功，把栈顶左括号弹出
            }
            else {                   // 如果 ch 不是右括号，那它就是左括号
                stk.push(ch);        // 把左括号压入栈
            }
        }
        return stk.empty();          // 遍历结束后，栈空说明全部匹配，返回 true；否则 false
    }
};

// 下面是测试用的 main 函数
int main() {
    Solution sol;                    // 创建 Solution 对象
    if(sol.isValid("()[]{}")){
        cout << "true\n";
    }
    else{
        cout << "false\n";
    }
    return 0;
}