struct ListNode* reverseKGroup(struct ListNode* head, int k) {
    struct ListNode* curr = head;
    for (int i = 0; i < k; i++) {
        if (!curr) return head;
        curr = curr->next;
    }
    struct ListNode* prev = NULL;
    curr = head;
    for (int i = 0; i < k; i++) {
        struct ListNode* nxt = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nxt;
    }
    head->next = reverseKGroup(curr, k);
    return prev;
}