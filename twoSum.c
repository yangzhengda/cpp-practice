/*
 * 1. 两数之和 (Two Sum)
 * 难度：简单
 * 标签：数组 / 哈希表
 *
 * 题目描述：
 *   给定一个整数数组 nums 和一个整数目标值 target，
 *   请你在该数组中找出 和为目标值 target 的那 两个 整数，
 *   并返回它们的数组下标。
 *
 *   你可以假设每种输入只会对应一个答案，并且你不能使用两次相同的元素。
 *   你可以按任意顺序返回答案。
 *
 * 示例 1：
 *   输入: nums = [2,7,11,15], target = 9
 *   输出: [0,1]
 *   解释: 因为 nums[0] + nums[1] == 9，返回 [0, 1]。
 */
#include <stdio.h>
#include <stdlib.h>

int *twoSum(int *nums, int numsSize, int target, int *returnSize) {
    /* 分配返回结果的数组，固定存放两个下标，由调用方负责 free */
    int *result = (int *)malloc(2 * sizeof(int));

    /* 外层循环：第一个数的下标 i */
    for (int i = 0; i < numsSize; i++) {
        /* 内层循环：第二个数的下标 j，从 i+1 开始，避免用同一个元素两次 */
        for (int j = i + 1; j < numsSize; j++) {
            /* 找到两数之和等于 target */
            if (nums[i] + nums[j] == target) {
                result[0] = i;
                result[1] = j;
                *returnSize = 2;
                return result;
            }
        }
    }
}

/* ===================== 测试主函数 ===================== */
int main() {
    int nums1[] = {2, 7, 11, 15};
    int returnSize1;
    int *res1 = twoSum(nums1, 4, 9, &returnSize1);
    printf("[%d,%d]\n", res1[0], res1[1]);
    free(res1);
    return 0;
}
