// Difficulty: Easy
// Topics: Array, Hash Table

use std::collections::HashMap;

impl Solution {
    pub fn two_sum(nums: Vec<i32>, target: i32) -> Vec<i32> {
        let mut seen = HashMap::new();

        for (i, &num) in nums.iter().enumerate() {
            let comp = target - num;
            // Search only earlier entries so the two indices are distinct.
            if let Some(&j) = seen.get(&comp) {
                // The input length limit keeps both indices within i32.
                return vec![j as i32, i as i32];
            }
            seen.insert(num, i);
        }

        vec![] // constraints guarantee a solution, but return [] if not found
    }
}
