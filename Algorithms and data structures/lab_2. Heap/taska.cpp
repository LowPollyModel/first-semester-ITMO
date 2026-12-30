#include <iostream>

bool night_build(const int* arr, const int size){
    for (int i{0}; i <= size; i++){
        if (i*2 + 1 <= size){
            if(arr[i] > arr[i*2 + 1]) 
                return false;
        } 
        if (i*2 + 2 <= size){
            if (arr[i] > arr[2*i + 2])
                return false;
        }
    }
    return true;
}


int main(){
    int n;
    std::cin >> n;
    int* arr = new int[n];
    for (int i = 0; i < n; i++){
        std::cin >> arr[i];
    }

    if (night_build(arr, n-1) == false)
        std::cout << "NO";
    else
        std::cout << "YES";

    delete[] arr;
    return 0;
}