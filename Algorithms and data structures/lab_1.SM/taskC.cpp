#include <iostream>
using namespace std;

void rewrite_two_set(int arr[][3], int all_l_or_r[][3], int k, int i){
    int index = 0;
    arr[k][index] = all_l_or_r[i][index];
    index++;
    arr[k][index] = all_l_or_r[i][index];
    index++;
    arr[k][index] = all_l_or_r[i][index];
}

void merge(int arr[][3], int l, int m, int r){
    int id_l = m - l + 1;
    int id_r = r - m;

    int all_l[id_l][3];
    int all_r[id_r][3]; 

    for (int i = 0; i < id_l; i++){
        for (int j = 0; j < 3; j++){
            all_l[i][j] = arr[l + i][j];
        }
    }
    for (int i = 0; i < id_r; i++){
        for (int j = 0; j < 3; j++){
            all_r[i][j] = arr[m + 1 + i][j];
        }
    }

    int i = 0;
    int j = 0;
    int k = l;

    while (i < id_l && j < id_r){
        if (all_l[i][0] < all_r[j][0]){
            rewrite_two_set(arr, all_l, k, i);
            i++;
        }
        else if (all_l[i][0] > all_r[j][0]){
            rewrite_two_set(arr, all_r, k, j);
            j++;
        }
        else{
            if (all_l[i][1] <= all_r[j][1]){
                rewrite_two_set(arr, all_l, k, i);
                i++;
            }
            else if (all_l[i][1] >= all_r[j][1]){
                rewrite_two_set(arr, all_r, k, j);
                j++;
            }
            else{
                if (all_l[i][1] < all_r[j][1]){
                    rewrite_two_set(arr, all_l, k, i);
                    i++;
                }
                else{
                    rewrite_two_set(arr, all_r, k, j);
                    j++;
                }
            }
        }
        k++;
    }

    while(i < id_l){
        rewrite_two_set(arr, all_l, k, i);
        i++;
        k++;
    }
    while(j < id_r){
        rewrite_two_set(arr, all_r, k, j);
        j++;
        k++;
    }

}

void merge_sort(int arr[][3], int l, int r){
    if (l < r){
        int m = (l+r)/2;
        merge_sort(arr, l, m);
        merge_sort(arr, m+1, r);
        merge(arr, l, m, r);
    }
}


int main(){
    int n;
    cin >> n;
    int arr[n][3];
    for (int i = 0; i < n; i++){
        for (int j = 0; j < 2; j++){
            cin >> arr[i][j]; 
        }
        arr[i][2] = i+1;
    }
    cout << endl;
    merge_sort(arr, 0, n-1);

    for (int i = 0; i < n; i++){
        cout << arr[i][2] << ' '; 
    }
}