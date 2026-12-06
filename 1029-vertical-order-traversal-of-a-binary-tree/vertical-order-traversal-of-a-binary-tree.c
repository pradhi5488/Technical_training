typedef struct {
    int col, row, val;
} NodeInfo;

int cmpNodeInfo(const void* a, const void* b) {
    NodeInfo* n1 = (NodeInfo*)a;
    NodeInfo* n2 = (NodeInfo*)b;
    if (n1->col != n2->col) return n1->col - n2->col;
    if (n1->row != n2->row) return n1->row - n2->row;
    return n1->val - n2->val;
}

void collectNodes(struct TreeNode* root, int row, int col, NodeInfo* arr, int* count) {
    if (!root) return;
    arr[*count] = (NodeInfo){col, row, root->val};
    (*count)++;
    collectNodes(root->left, row + 1, col - 1, arr, count);
    collectNodes(root->right, row + 1, col + 1, arr, count);
}

int** verticalTraversal(struct TreeNode* root, int* returnSize, int** returnColumnSizes) {
    NodeInfo arr[1005];
    int count = 0;
    collectNodes(root, 0, 0, arr, &count);
    qsort(arr, count, sizeof(NodeInfo), cmpNodeInfo);
    
    int** res = (int**)malloc(count * sizeof(int*));
    *returnColumnSizes = (int*)malloc(count * sizeof(int));
    *returnSize = 0;
    
    int i = 0;
    while (i < count) {
        int j = i;
        while (j < count && arr[j].col == arr[i].col) j++;
        int len = j - i;
        res[*returnSize] = (int*)malloc(len * sizeof(int));
        (*returnColumnSizes)[*returnSize] = len;
        for (int k = 0; k < len; k++) res[*returnSize][k] = arr[i + k].val;
        (*returnSize)++;
        i = j;
    }
    return res;
}