#include <iostream>


struct track{
    int x;
    int y;
    int id;
};

void merge(track* list, int l, int m, int r){
    track* temp = new track[r-l+1];
    int i = l;
    int j = m + 1;
    int k = 0;

    while (i <= m && j <= r){
        if (list[i].x > list[j].x){
            temp[k] = list[i];
            i++;
        }
        else if (list[i].x < list[j].x){
            temp[k] = list[j];
            j++;
        }
        else{
            if (list[i].y > list[j].y){
                temp[k] = list[i];
                i++;
            }
            else{
                temp[k] = list[j];
                j++;
            }
        }
        k++;
    }

    while(i <= m){
        temp[k] = list[i];
        i++;
        k++;
    }
    while(j <= r){
        temp[k] = list[j];
        j++;
        k++;
    }

    for (int i = 0; i < r-l+1; i++){
        list[l + i] = temp[i];
    }
    delete[] temp;
}



void merge_sort(track* list, int l, int r){
    if (l < r){
        int m = l + (r - l)/2;
        merge_sort(list, l, m);
        merge_sort(list, m+1, r);
        merge(list, l, m, r);
    }
}

int main(){
    int n;
    std::cin >> n;
    track* list = new track[n];
    for (int i = 0; i < n; i++){
        std::cin >> list[i].x >> list[i].y;
        list[i].id = i+1;
    }
    merge_sort(list, 0, n-1);

    int total_headliner = 0;
    int max_y = -2000000000;
    int* headliners = new int[n];

    for (int i = 0; i < n; i++){
        if(list[i].y > max_y){
            max_y = list[i].y;
            headliners[total_headliner] = list[i].id;  
            total_headliner++;
  
        }
    }
    std::cout << total_headliner << std::endl;
    for (int i = 0; i < total_headliner; i++){
        std::cout << headliners[i] << ' ';
    }
    delete[] list;
    delete[] headliners;
}