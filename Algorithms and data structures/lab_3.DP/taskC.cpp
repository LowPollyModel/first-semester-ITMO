#include <iostream>
#include <iomanip>

struct item{
    double coast{};
    int weight{};
};

void filling_backpack(const item* items,double* backpack, const int n, const int w){
    for (int i{}; i <= n; i++){
        for (int j{}; j <= w; j++){
            int curPos = i*(w+1) + j;

            if (i == 0 || j == 0){
                backpack[curPos] = 0;
                continue;
            }
            int upItem = (i-1)*(w+1) + j;

            if(items[i-1].weight <= j){
                double dontTakeItem = backpack[upItem];
                double takeItem = backpack[(i-1)*(w+1) + (j-items[i-1].weight)] + items[i-1].coast;
                if (takeItem >= dontTakeItem){
                    backpack[curPos] = takeItem;
                }
                else{
                    backpack[curPos] = dontTakeItem;
                }
            }
            else{
                backpack[curPos] = backpack[upItem];
            }
        }
    }
}

double getMax(double arg1, double arg2){
    if (arg1 >= arg2){
        return arg1;
    }
    return arg2;
}

int main(){
    int n, w;
    std::cin >> n >> w;

    item* items = new item[n];
    item* reversedItems = new item[n];
    double* backpack = new double[(n+1)*(w+1)];
    double* reversedBackpack = new double[(n+1)*(w+1)];
    
    for (int i = 0; i < n; i++){
        std::cin >> items[i].weight >> items[i].coast;  
    }

    for (int i = n-1; i >= 0; i--){
        reversedItems[i] = items[n - i - 1];
    }

    filling_backpack(items, backpack, n, w);
    filling_backpack(reversedItems, reversedBackpack, n,w);
    std::cout << std::fixed << std::setprecision(9);
    for (int i = 0; i < n; i++){
        double max{};
        for (int c = 0; c <= w; c++){
            double right = reversedBackpack[(n-1 - i)*(w+1) + (w-c)];
            double left = backpack[i*(w+1) + c];
            max = max < left + right ? left + right : max;
        }
        std::cout << max << '\n';
    }

    delete[] reversedBackpack;
    delete[] reversedItems; 
    delete[] items;
    delete[] backpack;
    return 0;
}