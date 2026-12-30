#include <iostream>

int getMax(int arg1, int arg2, int arg3){
    if (arg1 >= arg2){
        if (arg1 >= arg3){
            return arg1;
        }
        else{
            return arg3;
        }
    }
    else{
        if(arg2 >= arg3){
            return arg2;
        }
        else{
            return arg3;
        }
    }
}
int bypass(const char* swamp, int* cache, int n, int startPos){
    int path1{-1};
    int path3{-1};
    int path5{-1};
    

    if (cache[startPos] != -2){
        return cache[startPos];
    }
    if(startPos == n - 1){
        return 0;
    }
    if(startPos + 1 < n && swamp[startPos+1] != 'w'){
        if(swamp[startPos+1] == '.'){
            path1 = bypass(swamp, cache, n, startPos + 1);
        }
        else{
            int get = bypass(swamp, cache, n, startPos + 1);
            if (get != -1)
                path1 = get + 1;
        }
    }
    else{
        path1 = -1;
    }


    if(startPos + 3 < n && swamp[startPos+3] != 'w'){
        if(swamp[startPos+3] == '.'){
            path3 = bypass(swamp, cache, n, startPos + 3);
        }
        else{
            int get = bypass(swamp, cache, n, startPos + 3);
            if (get != -1)
                path3 = get + 1;
        }
    }
    else{
        path3 = -1;
    }

    if(startPos + 5 < n && swamp[startPos+5] != 'w'){
        if(swamp[startPos+5] == '.'){
            path5 = bypass(swamp, cache, n, startPos + 5);
        }
        else{
            int get = bypass(swamp, cache, n, startPos + 5);
            if (get != -1)
                path5 = get + 1;
        }
    }
    else{
        path5 = -1;
    }
    cache[startPos] = getMax(path1, path3, path5);
    return getMax(path1, path3, path5);
}

int main(){
    int n;

    std::cin >> n;

    char* swamp = new char[n];
    int* cache = new int[n];

    for (int i{}; i < n; i++){
        std::cin >> swamp[i];
        cache[i] = -2;
    }

    int ans = bypass(swamp,cache, n, 0);
    std::cout << ans;

    delete[] swamp;
    delete[] cache;
    return 0;
}