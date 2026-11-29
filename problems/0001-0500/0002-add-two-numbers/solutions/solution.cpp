// Difficulty: Medium
// Topics: Linked List, Math, Recursion

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */

class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        // The sentinel lets the first digit use the same append as the rest.
        ListNode dummy(0); // sentinel node
        ListNode* current = &dummy;
        int carry = 0;

        // A final carry can require a node after both lists end.
        while (l1 || l2 || carry) {
            int sum = carry;
            // An exhausted list contributes zero at this position.
            if (l1) {
                sum += l1->val;
                l1 = l1->next;
            }
            if (l2) {
                sum += l2->val;
                l2 = l2->next;
            }

            // Carry the tens digit forward and store the ones digit here.
            carry = sum / 10;
            current->next = new ListNode(sum % 10);
            current = current->next;
        }

        return dummy.next;
    }
};
