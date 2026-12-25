#include <stdio.h>
#include <stdlib.h>
#include "console_utf8.h"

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
    system("pause");
    return 0;
}
