#include <iostream>

void cout_sort(int* arr, int n){
    int count[101] = {0};

    for (int i = 0; i < n; i++){
        int rating = arr[i];
        int position_in_rate = 0;
        for (int j = 1; j <= rating; j++){
            position_in_rate += count[j];
        }
        std::cout << position_in_rate << ' ';
        count[rating]++;
    }
}

int main(){
    int n;
    std::cin >> n;
    int* arr = new int[n];
    for (int i = 0; i < n; i++){
        std::cin >> arr[i];
    }
    cout_sort(arr, n);
    delete[] arr;
}