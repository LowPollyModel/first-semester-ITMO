#include <iostream>
#include <cstdio>

int bin_search(long long* str, int start, int end, long long num){
    int mid{};
    while(start < end){
        mid = (start + end)/2;
        if(str[mid] < num){
            start = mid + 1;
        }
        else{
            end = mid;
        }
    }
    return start;
}

int maxSubstring(long long* str, long long* maxSub, int* tailIndex, int* parent, int n){
    int idx = 0;
    tailIndex[0] = 0;
    parent[0] = -1;

    for (int i = 1; i < n; i++){
        int toChange = 0;

        if (str[i] > maxSub[idx]){
            parent[i] = tailIndex[idx];
            idx++;
            maxSub[idx] = str[i];
            tailIndex[idx] = i;
        }
        else if(str[i] < maxSub[idx]){
            toChange = bin_search(maxSub, 0, idx+1, str[i]);

            if (toChange > 0){
                parent[i] = tailIndex[toChange-1];
            }
            else{
                parent[i] = -1;
            }

            maxSub[toChange] = str[i];
            tailIndex[toChange] = i;
        }
    }
    return idx + 1;
}

int main(){
    int n;
    std::cin >> n;

    long long* str = new long long[n];

    for (int i{}; i < n; i++){
        std::scanf("%lld", &str[i]);
    }

    long long* maxSub = new long long[n]{str[0]};

    for (int i = 1; i < n; i++){
        maxSub[i] = -9'223'372'036'854'775;
    }

    int* tailIndex = new int[n];
    int* parent = new int[n];

    int length = maxSubstring(str, maxSub, tailIndex, parent, n);
    long long* answer = new long long[length];

    int cur = tailIndex[length-1];
    for (int i = length-1; i >= 0; i--){
        answer[i] = str[cur];
        cur = parent[cur];
    }

    std::cout << length << '\n';
    for (int i = 0; i < length; i++){
        std::cout << answer[i] << ' ';
    }
    std::cout << '\n';

    delete[] tailIndex;
    delete[] parent;
    delete[] answer;
    delete[] str;
    delete[] maxSub;
    return 0;
}