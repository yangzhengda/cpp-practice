/*
 * 155. 最小栈 (Min Stack)
 * 难度：中等
 * 标签：栈 / 设计
 *
 * 题目描述：
 *   设计一个支持 push、pop、top 操作，并能在常数时间内检索到最小元素的栈。
 *
 *   实现 MinStack 类：
 *     - MinStack()           初始化堆栈对象。
 *     - void push(int value) 将元素 value 推入堆栈。
 *     - void pop()           删除堆栈顶部的元素。
 *     - int top()            获取堆栈顶部的元素。
 *     - int getMin()         获取堆栈中的最小元素。
 */
#include <stack>
#include <algorithm>   // std::min
#include <climits>
#include <iostream>
using namespace std;

class MinStack {
    stack<int> a_stack;
    stack<int> b_stack;
public:
    MinStack() {
        b_stack.push(INT_MAX);
    }
    
    void push(int value) {
        a_stack.push(value);
        b_stack.push(min(b_stack.top(),value));
    }
    
    void pop() {
        a_stack.pop();
        b_stack.pop();
    }
    
    int top() {
        return a_stack.top();
    }
    
    int getMin() {
        return b_stack.top();
    }
};

int main() {
    MinStack* obj = new MinStack();
    obj->push(3);
    obj->push(1);
    obj->push(2);
    cout << "top: " << obj->top() << "\n";      // 2
    cout << "min: " << obj->getMin() << "\n";   // 1
    obj->pop();
    cout << "top: " << obj->top() << "\n";      // 1
    cout << "min: " << obj->getMin() << "\n";   // 1
    obj->pop();
    cout << "top: " << obj->top() << "\n";      // 3
    cout << "min: " << obj->getMin() << "\n";   // 3
    delete obj;//写 new 了就要 delete，没写就不用。
    return 0;
}