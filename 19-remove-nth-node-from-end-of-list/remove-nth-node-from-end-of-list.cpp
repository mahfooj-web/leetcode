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
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        // Dummy node before head, for the "remove the head" edge case
        ListNode dummy(0, head);
        ListNode *slow = &dummy, *fast = &dummy;

        // Move fast n+1 steps ahead -> gap of n nodes between slow and fast
        for (int i = 0; i <= n; i++) fast = fast->next;

        // Move both together until fast reaches the end (nullptr).
        // slow ends up just before the node to delete.
        while (fast) {
            slow = slow->next;
            fast = fast->next;
        }

        // unlink the target node
        slow->next = slow->next->next;

        return dummy.next;
    }
};