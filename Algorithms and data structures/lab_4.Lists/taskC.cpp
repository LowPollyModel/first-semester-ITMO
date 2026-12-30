#include <cstddef>
#include <iostream>

struct listItem{
    unsigned long long item_value{};
    listItem* pointer_to_next_item{nullptr};
    listItem* pointer_to_past_item{nullptr};
};

void addRight(unsigned long long arg, listItem*& last_item){
    listItem* const item = new listItem;
    item ->item_value = arg;
    item ->pointer_to_past_item = last_item;

    if (last_item != nullptr){
        last_item ->pointer_to_next_item = item;
    }
    last_item = item;
}

void swapToRight(unsigned long long arg, listItem*& first_item, listItem*& last_item){
    listItem* temp = nullptr;
    temp = first_item ->pointer_to_next_item;
    first_item ->pointer_to_next_item ->pointer_to_past_item = nullptr;

    first_item -> item_value = arg;
    first_item -> pointer_to_next_item = nullptr;
    
    first_item ->pointer_to_past_item = last_item;

    last_item ->pointer_to_next_item =first_item;

    last_item = first_item;
    first_item = temp;
}

void swapToLeft(unsigned long long arg, listItem*& first_item, listItem*& last_item){
    listItem* temp = nullptr;
    temp = last_item ->pointer_to_past_item;
    last_item ->pointer_to_past_item ->pointer_to_next_item = nullptr;

    last_item -> item_value = arg;
    last_item -> pointer_to_past_item = nullptr;
    
    last_item ->pointer_to_next_item = first_item;
    
    first_item ->pointer_to_past_item = last_item;

    first_item = last_item;
    last_item = temp;
}

void deleteAllItems(listItem*& first_item){
    listItem* temp = first_item;
    first_item = temp -> pointer_to_next_item;
    delete temp;
}

void giveAns(listItem* last_point){
    if (last_point ->pointer_to_past_item != nullptr)
        giveAns(last_point ->pointer_to_past_item);
    std::cout << last_point ->item_value << ' ';
}

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    unsigned long long arg{};
    listItem* last_point{nullptr};
    listItem* first_point{nullptr};

    int n, k;
    std::cin >> n >> k;

    for (int i{}; i < n; i++){
        std::cin >> arg;

        addRight(arg, last_point);
        
        if (first_point == nullptr){
            first_point = last_point;
        }        
    }

    for (int i{}; i < k; i++){
        unsigned long long x = first_point ->item_value;
        unsigned long long y = last_point ->item_value;

        if (x < y){
            swapToRight((x + y) % 1073741824,first_point, last_point);
        }
        else{
            if (n == 1){
                first_point ->item_value = 0;
                break;
            }
            swapToLeft((1073741824ULL + y - x) % 1073741824ULL, first_point, last_point);
        }
    }

    giveAns(last_point);

    while (first_point != nullptr)
        deleteAllItems(first_point);
}