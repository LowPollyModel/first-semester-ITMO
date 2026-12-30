#include <iostream>

void sift_down(int* arr, int start_idx, const int& heap_size){
    while(true){
        int left_child = start_idx * 2 + 1;
        int right_child = start_idx * 2 + 2;
        int swp_idx = start_idx;

        if(left_child < heap_size && arr[left_child] > arr[swp_idx]){
            swp_idx = left_child;
        }
        if((right_child < heap_size) && (arr[right_child] > arr[swp_idx])){
            swp_idx = right_child;
        }

        if(swp_idx == start_idx) break;

        std::swap(arr[start_idx], arr[swp_idx]);
        start_idx = swp_idx;
    }
}

void heap_sort(int* arr, int heap_size){
    for (int i = heap_size / 2 - 1; i >= 0; i--){
        sift_down(arr, i, heap_size);
    }
    
    while(heap_size > 0){
        std::swap(arr[0], arr[heap_size - 1]);
        heap_size--;
        sift_down(arr, 0, heap_size);
    }
}


int main(){
    int n;
    std::cin >> n;
    int* arr = new int[n];
    for (int i = 0; i < n; i++){
        std::cin >> arr[i];
    }

    heap_sort(arr, n);

    for (int i = 0; i < n; i++){
        std::cout << arr[i] << ' ';
    }
    return 0;
}