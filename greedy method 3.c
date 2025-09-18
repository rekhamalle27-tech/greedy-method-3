#include <stdio.h>

typedef struct {
    int weight;
    int profit;
    float ratio;
} Item;

void fractionalKnapsackRatio(Item arr[], int n, int W) {
    int i, j;
    
    for(i = 0; i < n; i++)
        arr[i].ratio = (float)arr[i].profit / arr[i].weight;

    
    for(i = 0; i < n-1; i++) {
        for(j = i+1; j < n; j++) {
            if(arr[i].ratio < arr[j].ratio) {
                Item temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    float totalProfit = 0.0;
    for(i = 0; i < n && W > 0; i++) {
        if(arr[i].weight <= W) {
            W -= arr[i].weight;
            totalProfit += arr[i].profit;
        } else {
            totalProfit += arr[i].ratio * W;
            W = 0;
        }
    }

    printf("Max profit (using profit/weight ratio): %.2f\n", totalProfit);
}

int main() {
    Item items[] = {{40,400}, {30,300}, {20,200}};
    int n = 3;
    int W = 50;
    fractionalKnapsackRatio(items, n, W);
    return 0;
}

