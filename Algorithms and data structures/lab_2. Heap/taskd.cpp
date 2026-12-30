#include <iostream>
#include <cctype>
#include <sys/types.h>

struct cores{
    long long rate{};
    long long procces_complection{};
};

struct procceses{
    int start{};
    int duration{};
};

void sift_up(cores* round, int start_idx, bool is_rate){
    if (is_rate){
        while(true){
            if (start_idx == 0){
                break;
            }
            int par = (start_idx - 1) / 2;
            if (round[start_idx].rate < round[par].rate){
                std::swap(round[start_idx], round[par]);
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
            if (round[start_idx].procces_complection < round[par].procces_complection){
                std::swap(round[start_idx], round[par]);
                start_idx = par;
            }
            else{
                break;
            }
        }
    }
    
}

void sift_down(cores* round, int start_idx, const int heap_size, bool is_rate){
    if(is_rate){
        while(true){
            int left_child = start_idx * 2 + 1;
            int right_child = start_idx * 2 + 2;
            int swp_idx = start_idx;

            if(left_child < heap_size && round[left_child].rate < round[swp_idx].rate){
                swp_idx = left_child;
            }
            if((right_child < heap_size) && (round[right_child].rate < round[swp_idx].rate)){
                swp_idx = right_child;
            }

            if(swp_idx == start_idx) break;

            std::swap(round[start_idx], round[swp_idx]);
            start_idx = swp_idx;
        }
    }
    else{
        while(true){
            int left_child = start_idx * 2 + 1;
            int right_child = start_idx * 2 + 2;
            int swp_idx = start_idx;

            if(left_child < heap_size && round[left_child].procces_complection < round[swp_idx].procces_complection){
                swp_idx = left_child;
            }
            if((right_child < heap_size) && (round[right_child].procces_complection < round[swp_idx].procces_complection)){
                swp_idx = right_child;
            }

            if(swp_idx == start_idx) break;

            std::swap(round[start_idx], round[swp_idx]);
            start_idx = swp_idx;
        }
    }
}

void heap_sort(cores* round, int heap_size, bool is_rate){
    for (int i = heap_size / 2 - 1; i >= 0; i--){
        sift_down(round, i, heap_size, is_rate);
    }
    
    while(heap_size > 0){
        std::swap(round[0], round[heap_size - 1]);
        heap_size--;
        sift_down(round, 0, heap_size, is_rate);
    }
}

void add(cores* round, int& heap_size, cores adding_el, bool is_rate){
    heap_size++;
    round[heap_size - 1] = adding_el;
    sift_up(round, heap_size-1, is_rate);
}

void extract(cores* round, int& heap_size, int del_idx, bool is_rate){
    std::swap(round[del_idx], round[heap_size-1]);
    heap_size--;
    sift_down(round, 0, heap_size, is_rate);
}

void total_cost(int core_count, int procces_count, long long& ans){
    cores* free_round = new cores[core_count];
    cores* buzy_round = new cores[core_count];
    int free_heapsize = 0;
    int buzy_heapsize = 0;

    for (int i = 0; i < core_count; i++){
        cores core;
        std::cin >> core.rate;
        add(free_round, free_heapsize, core, true);
    }

    for (int i = 0;i < procces_count; i++){
        procceses proc;
        std::cin >> proc.start >> proc.duration;

        while (buzy_heapsize > 0 && proc.start >= buzy_round[0].procces_complection){
            buzy_round[0].procces_complection = 0;
            add(free_round, free_heapsize, buzy_round[0], true);
            extract(buzy_round, buzy_heapsize, 0, false);   
        }

        if (free_heapsize > 0 && proc.start >= free_round[0].procces_complection){
            free_round[0].procces_complection = proc.duration + proc.start;
            ans = ans + free_round[0].rate * proc.duration;

            add(buzy_round, buzy_heapsize, free_round[0], false);
            extract(free_round, free_heapsize, 0, true);
        }
    }
    delete[] free_round;
    delete[] buzy_round;
}

int main(){
    int core_count{};
    int procces_count{};
    long long ans{};
    std::cin >> core_count;
    std::cin >> procces_count;

    total_cost(core_count, procces_count, ans);

    std::cout << ans << '\n';
}