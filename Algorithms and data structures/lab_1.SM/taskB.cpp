#include <iostream>
using namespace std;
#include <random>

void swap(int& arg1, int& arg2){
    int temp = arg1;
    arg1 = arg2;
    arg2 = temp;
}

void quick_sort(int arr[], int l, int r, mt19937 gen){
    uniform_int_distribution<int> dist(l, r-1);
    int rand = dist(gen);
    int piv = arr[rand];
    int i = l;
    int j = r;
    

    while(i <= j){
        while (arr[i] < piv){
            i++;
        }
        while (piv < arr[j]){
            j--;
        }
        if (i <= j){
            swap(arr[i], arr[j]);
            i++;
            j--;
        }
    }

    if(l < j){
        quick_sort(arr, l, j, gen);
    }
    if(r > i){
        quick_sort(arr, i, r, gen);
    }
    
}



int main(){
    int n;
    cin >> n;
    int arr[n];
    random_device rand;
    mt19937 gen(rand());

    for (int i = 0; i < n; ++i){
        cin >> arr[i];
    }
    quick_sort(arr, 0, n-1, gen);

    for (int i = 0; i < n; ++i){
        cout << arr[i] << ' ';
    }

}