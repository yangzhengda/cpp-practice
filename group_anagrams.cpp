// 字母异位词分组 (LeetCode 49) —— 排序签名法
// 思路: 字母异位词排序后必定相同, 把排序结果当作 "签名",
//       签名相同的字符串就分到同一组.
// 编译: g++ -o group_anagrams group_anagrams.cpp

#include "console_utf8.h"   // Windows 控制台切 UTF-8, 防止中文乱码

#include <algorithm>        // sort
#include <iostream>
#include <string>
#include <unordered_map>    // 哈希表: 签名 -> 该组的字符串列表
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        // key   : 排序后的字符串 (签名), 如 "eat" -> "aet"
        // value : 所有签名相同的原始字符串
        unordered_map<string, vector<string>> mp;

        // 1. 遍历每个字符串, 按签名归组
        for (string& str : strs) {
            string key = str;                   // 复制一份, 不能直接排序原串
            sort(key.begin(), key.end());       // 排序得到签名
            mp[key].emplace_back(str);          // 签名对应的组里追加原串
                                                // 若 key 首次出现, mp[key] 会自动创建空 vector
        }

        // 2. 把哈希表里的所有分组取出来, 组成结果
        vector<vector<string>> ans;
        for (auto it = mp.begin(); it != mp.end(); ++it) {
            ans.emplace_back(it->second);       // it->first 是签名, it->second 是分组
        }
        return ans;
    }
};

// 打印结果, 方便验证
void printGroups(const vector<vector<string>>& groups) {
    cout << "[";
    for (size_t i = 0; i < groups.size(); ++i) {
        cout << "[";
        for (size_t j = 0; j < groups[i].size(); ++j) {
            cout << "\"" << groups[i][j] << "\"";
            if (j + 1 < groups[i].size()) cout << ",";
        }
        cout << "]";
        if (i + 1 < groups.size()) cout << ",";   // 组间逗号
    }
    cout << "]" << endl;
}

int main() {
    Solution sol;

    // 示例 1: 预期 [[bat],[nat,tan],[ate,eat,tea]] (组内/组间顺序任意)
    vector<string> strs1 = {"eat", "tea", "tan", "ate", "nat", "bat"};
    cout << "示例 1: ";
    printGroups(sol.groupAnagrams(strs1));

    // 示例 2: 空字符串自成一组
    vector<string> strs2 = {""};
    cout << "示例 2: ";
    printGroups(sol.groupAnagrams(strs2));

    // 示例 3: 单个字符自成一组
    vector<string> strs3 = {"a"};
    cout << "示例 3: ";
    printGroups(sol.groupAnagrams(strs3));

    return 0;
}
