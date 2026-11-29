#include <iostream>
#include <vector>
using namespace std;

/* demo1_remove_duplicates.cpp —— LeetCode 26：写指针法 */
class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        if (nums.empty()) return 0;
        int k = 1;                          // k = 下一个要写入的位置，也是最终长度
        for (size_t i = 1; i < nums.size(); i++) {
            if (nums[i] != nums[k - 1]) {   // 与"已保留的最后一个"比较
                nums[k] = nums[i];          // 原地覆盖，不改 size
                k++;
            }
        }
        return k;
    }
};

void run(vector<int> v) {
    Solution s;
    int k = s.removeDuplicates(v);
    cout << "k = " << k << "  前k个: ";
    for (int i = 0; i < k; i++) cout << v[i] << " ";
    cout << "  | 整个数组: ";
    for (size_t i = 0; i < v.size(); i++) cout << v[i] << " ";
    cout << "\n";
}

int main() {
    run({1,1,2});
    run({0,0,1,1,1,2,2,3,3,4});
    run({1});
    run({});
    run({1,1,1,1});
    return 0;
}
