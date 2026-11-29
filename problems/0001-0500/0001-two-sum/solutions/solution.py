# Difficulty: Easy
# Topics: Array, Hash Table

from typing import List

class Solution:
    def twoSum(self, nums: List[int], target: int) -> List[int]:
        seen = {}  # value -> index
        for i, num in enumerate(nums):
            # The complement is the only value that can complete this pair.
            comp = target - num
            if comp in seen:
                return [seen[comp], i]
            # Insert after checking so this index can't match itself.
            seen[num] = i
        # Per constraints, there is exactly one solution, but return empty if not found
        return []
