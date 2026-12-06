struct Node* connect(struct Node* root) {
    if (!root) return NULL;
    
    struct Node* leftmost = root;
    
    while (leftmost->left) {
        struct Node* curr = leftmost;
        while (curr) {
            // Connect left child to right child of the same parent
            curr->left->next = curr->right;
            
            // Connect right child to the next parent's left child
            if (curr->next) {
                curr->right->next = curr->next->left;
            }
            curr = curr->next;
        }
        leftmost = leftmost->left;
    }
    
    return root;
}