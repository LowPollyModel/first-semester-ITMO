#include <cstdio>
#include <iostream>

struct commands{
    char insert[7] = {'I', 'n', 's', 'e', 'r', 't', '\0'};
    char get_min[8] = {'G', 'e', 't', 'M', 'i', 'n', '\0'};
    char get_max[8] = {'G', 'e', 't', 'M', 'a', 'x', '\0'};
};

void sift_up(int* arr, int start_idx, bool max_heap){
    if(max_heap){
        while(true){
            if (start_idx == 0){
                break;
            }
            int par = (start_idx - 1) / 2;
            if (arr[start_idx] > arr[par]){
                std::swap(arr[start_idx], arr[par]);
                start_idx = par;
            }
            else{
                break;
            }
        }
    }
    else{
        while(true){
            if (start_idx == 0){
                break;
            }
            int par = (start_idx - 1) / 2;
            if (arr[start_idx] < arr[par]){
                std::swap(arr[start_idx], arr[par]);
                start_idx = par;
            }
            else{
                break;
            }
        }
    }
    
}

void sift_down(int* arr,int start_idx, int heap_size, bool max_heap){
    while (true){
        int f_child = start_idx * 2 + 1;
        int s_child = start_idx * 2 + 2;
        int swp_idx = start_idx;
        if (max_heap){
            if (f_child < heap_size && arr[f_child] > arr[swp_idx]){
                swp_idx = f_child;
            }
            if (s_child < heap_size && arr[s_child] > arr[swp_idx]){
                swp_idx = s_child;
            }
        }
        else{
            if (f_child < heap_size && arr[f_child] < arr[swp_idx]){
                swp_idx = f_child;
            }
            if (s_child < heap_size && arr[s_child] < arr[swp_idx]){
                swp_idx = s_child;
            }
        }

        if(swp_idx == start_idx){
            break;
        }

        std::swap(arr[start_idx], arr[swp_idx]);
        start_idx = swp_idx;
    }
}

void heap_sort(int* arr, int heap_size, bool max_heap){
    for (int i = heap_size / 2 - 1; i >= 0; i--){
        sift_down(arr, i, heap_size, max_heap);
    }
    
    while(heap_size > 0){
        std::swap(arr[0], arr[heap_size - 1]);
        heap_size--;
        sift_down(arr, 0, heap_size, max_heap);
    }
}

void add(int *arr, int& heap_size, int adding_el, bool max_heap){
    heap_size++;
    arr[heap_size - 1] = adding_el;
    sift_up(arr, heap_size-1, max_heap);
}

void extract(int* arr, int& heap_size, int del_idx, bool max_heap){
    std::swap(arr[del_idx], arr[heap_size-1]);
    heap_size--;
    sift_down(arr, 0, heap_size, max_heap);
}


int cmd_check(char* cmd, int cmd_num){
    commands command;
    int i{};
    if (cmd_num == 0){
        while(cmd[i] != '\0' && i < 6){
            if (command.insert[i] != cmd[i]){
                return 1;
            }
            i++;
        }
        if (i == 6 && cmd[6] == '(') return 0;
    }
    else if(cmd_num == 1){
        while(cmd[i] != '\0' && i < 6){
            if (command.get_min[i] != cmd[i]){
                return 1;
            }
            i++;
        }
        if (i == 6 && cmd[6] == '\0') return 0;
    }
    else if(cmd_num == 2){
        while(cmd[i] != '\0' && i < 6){
            if (command.get_max[i] != cmd[i]){
                return 1;
            }
            i++;
        }
        if (i == 6 && cmd[6] == '\0') return 0;
    }
    return 1;
}


int parse(int* min_arr, int* max_arr, int* del_min_arr, int* del_max_arr, int q){
    int min_size = 0;
    int max_size = 0;
    int del_min_size = 0;
    int del_max_size = 0;
    for (int i = 0; i < q; i++){
        char cmd[20]{};
        scanf("%s", cmd);

        if (cmd[0] == 'I'){
            if (cmd_check(cmd, 0) == 1) 
                return 1;
            int x;
            sscanf(cmd, "Insert(%d)", &x);
            add(min_arr, min_size, x, false);
            add(max_arr, max_size, x, true);
        }
        else if(cmd[0] == 'G' && cmd[5] == 'n' && min_size > 0){
            if (cmd_check(cmd, 1) == 1) 
                return 1;
            while(del_min_size > 0 && min_arr[0] == del_min_arr[0]){
                extract(min_arr, min_size, 0, false);
                extract(del_min_arr, del_min_size, 0, false);
            }
            int ans = min_arr[0];
            std::cout << ans << '\n';
            extract(min_arr, min_size, 0, false);
            add(del_max_arr, del_max_size, ans, true);

        }
        else if(cmd[0] == 'G' && cmd[5] == 'x' && max_size > 0){
            if (cmd_check(cmd, 2) == 1) 
                return 1; 
            while(del_max_size > 0 && max_arr[0] == del_max_arr[0]){
                extract(max_arr, max_size, 0, true);
                extract(del_max_arr, del_max_size, 0, true);
            }
            int ans = max_arr[0];
            std::cout << ans << '\n';
            extract(max_arr, max_size, 0, true);
            add(del_min_arr, del_min_size, ans, false);
        }
        else{
            return 1;
        }
    }
    return 0;
}


int main(){
    int q;
    int min_arr[100'000]{};
    int max_arr[100'000]{};
    int del_min_arr[100'000]{};
    int del_max_arr[100'000]{};


    std::cin >> q;
    while(true){
        if (parse(min_arr, max_arr, del_min_arr, del_max_arr, q) == 0) break;
        std::cerr << "Некорректная команда. Повторите ввод команд заново" << '\n';
    }

}