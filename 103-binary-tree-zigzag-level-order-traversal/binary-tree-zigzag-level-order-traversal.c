int** zigzagLevelOrder(struct TreeNode* root, int* returnSize, int** returnColumnSizes) {
    *returnSize = 0;
    if (!root) return NULL;
    
    int** res = (int**)malloc(2005 * sizeof(int*));
    *returnColumnSizes = (int*)malloc(2005 * sizeof(int));
    struct TreeNode** q = (struct TreeNode**)malloc(2005 * sizeof(struct TreeNode*));
    int front = 0, rear = 0;
    bool leftToRight = true;
    q[rear++] = root;
    
    while (front < rear) {
        int size = rear - front;
        res[*returnSize] = (int*)malloc(size * sizeof(int));
        (*returnColumnSizes)[*returnSize] = size;
        for (int i = 0; i < size; i++) {
            struct TreeNode* node = q[front++];
            int idx = leftToRight ? i : (size - 1 - i);
            res[*returnSize][idx] = node->val;
            if (node->left) q[rear++] = node->left;
            if (node->right) q[rear++] = node->right;
        }
        leftToRight = !leftToRight;
        (*returnSize)++;
    }
    free(q);
    return res;
}