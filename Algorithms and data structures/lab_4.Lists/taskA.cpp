#include <cstddef>
#include <iostream>
#include <string>

struct listItem{
    std::string item_value;
    listItem* pointer_to_next_item{nullptr};
};

listItem* add(std::string arg, listItem*& past_item){
    listItem* const item = new listItem;
    item -> item_value = arg;
    
    if(past_item != nullptr){
        past_item -> pointer_to_next_item = item;
    }
    return item; 
}

void extract(listItem*& first_item){
    std::cout << first_item ->item_value << '\n';

    listItem* temp = first_item;
    first_item = temp -> pointer_to_next_item;
    delete temp;
    
}

void deleteAllItems(listItem*& first_item){
    listItem* temp = first_item;
    first_item = temp -> pointer_to_next_item;
    delete temp;
}

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string arg;
    listItem* last_point{nullptr};
    listItem* first_point{nullptr};

    int n;
    std::cin >> n;

    for (int i{}; i < n; i++){
        std::cin >> arg;

        if (arg == "+"){
            std::cin >> arg;
            listItem* item = add(arg, last_point);

            if (first_point == nullptr){
                first_point = item;
            }

            last_point = item;
        }
        else if (first_point != nullptr && arg == "-"){
            extract(first_point);
            if(first_point == nullptr)
                last_point = nullptr;
        }
    }

    while (first_point != nullptr)
        deleteAllItems(first_point);
}