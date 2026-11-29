# Difficulty: Medium
# Topics: Array, Hash Table, String, Trie, Sorting, Heap (Priority Queue), Bucket Sort, Counting

from collections import Counter

class Solution:
    def topKFrequent(self, words: list[str], k: int) -> list[str]:
        # Count occurrences so each distinct word is ranked once.
        freq = Counter(words)
        # Negate the frequency for descending counts while keeping alphabetical ties.
        sorted_words = sorted(freq.keys(), key=lambda w: (-freq[w], w))
        return sorted_words[:k]
