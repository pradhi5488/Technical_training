typedef struct {
    int price[10005];
    int span[10005];
    int top;
} StockSpanner;

StockSpanner* stockSpannerCreate() {
    StockSpanner* obj = (StockSpanner*)malloc(sizeof(StockSpanner));
    obj->top = -1;
    return obj;
}

int stockSpannerNext(StockSpanner* obj, int price) {
    int span = 1;
    while (obj->top >= 0 && obj->price[obj->top] <= price) {
        span += obj->span[obj->top--];
    }
    obj->top++;
    obj->price[obj->top] = price;
    obj->span[obj->top] = span;
    return span;
}

void stockSpannerFree(StockSpanner* obj) {
    free(obj);
}