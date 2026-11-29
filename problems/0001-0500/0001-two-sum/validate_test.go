package main

import "testing"

func TestTwoSum(t *testing.T) {
	cases := []struct {
		nums   []int
		target int
		first  int
		second int
	}{
		{[]int{2, 7, 11, 15}, 9, 0, 1},
		{[]int{3, 2, 4}, 6, 1, 2},
		{[]int{3, 3}, 6, 0, 1},
		{[]int{-8, -3, 4, 10}, -11, 0, 1},
		{[]int{1_000_000_000, -1_000_000_000, 0}, -1_000_000_000, 1, 2},
	}
	for _, tc := range cases {
		result := twoSum(tc.nums, tc.target)
		if len(result) != 2 ||
			!((result[0] == tc.first && result[1] == tc.second) ||
				(result[0] == tc.second && result[1] == tc.first)) {
			t.Errorf("twoSum(%v, %d) = %v, want indices %d and %d",
				tc.nums, tc.target, result, tc.first, tc.second)
		}
	}
}
