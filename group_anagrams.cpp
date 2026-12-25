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

int main() {
    Solution s;
    vector<string> strs = {"eat","tea","tan","ate","nat","bat"};
    auto ans = s.groupAnagrams(strs);
    cout << "[";
    for (const auto& group : ans) {
        cout << "[";
        for (int i = 0; i < group.size(); ++i) {
            if (i != 0) cout << ",";         // 不是第一个才加逗号 (i 为 0 表示第一个元素)
            cout << "\"" << group[i] << "\"";   // 单词前后加引号
        }
        cout << "]";
    }
    cout << "]\n";
    return 0;
}
