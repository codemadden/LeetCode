// Difficulty: Easy
// Topics: Array, Hash Table

package main

func twoSum(nums []int, target int) []int {
	seen := make(map[int]int) // value -> index

	for i, num := range nums {
		complement := target - num
		// The presence flag distinguishes a missing key from index zero.
		if j, ok := seen[complement]; ok {
			return []int{j, i}
		}
		// Insert after the lookup so this index can't match itself.
		seen[num] = i
	}
	return []int{} // never reached, since one solution is guaranteed
}
