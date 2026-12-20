"""LeetCode 1 - Two Sum

Approach: one pass with a hash map from value to index. For each number, look
up its complement (target - num) in the map. If it is there, we have the pair;
if not, store the number and keep walking. Checking before inserting means an
element can never be paired with itself.

Time: O(n). Space: O(n).
"""

from typing import List


def two_sum(nums: List[int], target: int) -> List[int]:
    seen = {}
    for index, num in enumerate(nums):
        complement = target - num
        if complement in seen:
            return [seen[complement], index]
        seen[num] = index
    return []


if __name__ == "__main__":
    assert two_sum([2, 7, 11, 15], 9) == [0, 1]
    assert two_sum([3, 2, 4], 6) == [1, 2]
    assert two_sum([3, 3], 6) == [0, 1]
    print("ok")
