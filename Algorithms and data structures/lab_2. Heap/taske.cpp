#include <cstdint>
#include <iostream>

struct requests{
    uint32_t time{};
    uint16_t blockNo{};
    char cmd{};
};

struct blocks_type{
    uint16_t block_number{};
    uint32_t ends_time{};
};

void sift_up(blocks_type* order, uint32_t start_idx, const bool buzy){
    if (buzy){
        while(true){
            if (start_idx == 0){
                break;
            }
            int par = (start_idx - 1) / 2;
            if (order[start_idx].ends_time < order[par].ends_time){
                std::swap(order[start_idx], order[par]);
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
            if (order[start_idx].block_number < order[par].block_number){
                std::swap(order[start_idx], order[par]);
                start_idx = par;
            }
            else{
                break;
            }
        }
    }
    
}

void sift_down(blocks_type* order, uint32_t start_idx, const uint32_t heap_size, const bool buzy){
    if(buzy){
        while(true){
            int left_child = start_idx * 2 + 1;
            int right_child = start_idx * 2 + 2;
            int swp_idx = start_idx;

            if(left_child < heap_size && order[left_child].ends_time < order[swp_idx].ends_time){
                swp_idx = left_child;
            }
            if((right_child < heap_size) && (order[right_child].ends_time < order[swp_idx].ends_time)){
                swp_idx = right_child;
            }

            if(swp_idx == start_idx) break;

            std::swap(order[start_idx], order[swp_idx]);
            start_idx = swp_idx;
        }
    }
    else{
        while(true){
            int left_child = start_idx * 2 + 1;
            int right_child = start_idx * 2 + 2;
            int swp_idx = start_idx;

            if(left_child < heap_size && order[left_child].block_number < order[swp_idx].block_number){
                swp_idx = left_child;
            }
            if((right_child < heap_size) && (order[right_child].block_number < order[swp_idx].block_number)){
                swp_idx = right_child;
            }

            if(swp_idx == start_idx) break;

            std::swap(order[start_idx], order[swp_idx]);
            start_idx = swp_idx;
        }
    }
}

void heap_sort(blocks_type* order, uint32_t heap_size,const bool buzy){
    for (int i = heap_size / 2 - 1; i >= 0; i--){
        sift_down(order, i, heap_size, buzy);
    }
    
    while(heap_size > 0){
        std::swap(order[0], order[heap_size - 1]);
        heap_size--;
        sift_down(order, 0, heap_size, buzy);
    }
}

void add(blocks_type* order, uint32_t& heap_size, blocks_type adding_el,const bool buzy){
    heap_size++;
    order[heap_size - 1] = adding_el;
    sift_up(order, heap_size-1, buzy);
}

void extract(blocks_type* order, uint32_t& heap_size, uint32_t del_idx,const bool buzy){
    std::swap(order[del_idx], order[heap_size-1]);
    heap_size--;
    sift_down(order, 0, heap_size, buzy);
}

void parse(){
    const uint32_t blocks_base_size = 85'000;

    uint32_t free_size = blocks_base_size;
    uint32_t buzy_size = blocks_base_size;

    uint32_t time_list[blocks_base_size]{};

    blocks_type free_blocks[free_size];
    blocks_type buzy_blocks[buzy_size];

    buzy_size = 0;
    free_size = 0;
    
    for (int i = 1; i <= 30'000; i++){
        blocks_type block;
        block.block_number = i;

        add(free_blocks, free_size, block, false);
    }
    requests request;
    while(std::cin >> request.time >> request.cmd){
        if(request.cmd != '+' && request.cmd != '.')
            std::cerr << "Некорректная команда! Повторите ввод";

        while (buzy_size > 0 && buzy_blocks[0].ends_time <= request.time){
            if (time_list[buzy_blocks[0].block_number] == buzy_blocks[0].ends_time){
                blocks_type free_b;
                free_b.block_number = buzy_blocks[0].block_number;

                add(free_blocks, free_size, free_b, false);  
                time_list[buzy_blocks[0].block_number] = 0;
            }
            extract(buzy_blocks, buzy_size, 0, true);
        } 

        if (request.cmd == '+'){
            free_blocks[0].ends_time = request.time + 600;
            time_list[free_blocks[0].block_number] = free_blocks[0].ends_time;
            std::cout << free_blocks[0].block_number << '\n';

            add(buzy_blocks, buzy_size, free_blocks[0], true);
            extract(free_blocks, free_size, 0, false);

        }
        else{
            std::cin >> request.blockNo;
            if (time_list[request.blockNo] > request.time){
                time_list[request.blockNo] = request.time + 600;

                blocks_type upd_block;
                upd_block.block_number = request.blockNo;
                upd_block.ends_time = time_list[request.blockNo];
                add(buzy_blocks, buzy_size, upd_block, true);
                std::cout << '+' << '\n';
            }
            else{
                std::cout << '-' << '\n';
            }
        }
    }
}

int main(){
    parse();

    return 0;
}