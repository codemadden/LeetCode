struct Solution;
include!("solutions/solution.rs");

#[test]
fn two_sum_cases() {
    let cases = [
        (vec![2, 7, 11, 15], 9, [0, 1]),
        (vec![3, 2, 4], 6, [1, 2]),
        (vec![3, 3], 6, [0, 1]),
        (vec![-8, -3, 4, 10], -11, [0, 1]),
        (vec![1_000_000_000, -1_000_000_000, 0], -1_000_000_000, [1, 2]),
    ];
    for (nums, target, expected) in cases {
        let mut result = Solution::two_sum(nums, target);
        result.sort_unstable();
        assert_eq!(result.as_slice(), expected.as_slice());
    }
}
