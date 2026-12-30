#include <iostream>
#include <string>

struct listItem{
    char item_value{};
    listItem* pointer_to_next_item{nullptr};
};

void add(char arg, listItem*& first_item){
    listItem* const item = new listItem;
    item -> item_value = arg;
    item -> pointer_to_next_item = first_item;
    first_item = item;
}

void deleteItem(listItem*& first_item){
    listItem* temp = first_item;
    first_item = temp -> pointer_to_next_item;
    delete temp;
}

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int k;
    std::cin >> k;

    std::string key;
    std::cin >> key;

    int n = key.size();
    int to_delete = n - k;
    listItem* first_point{nullptr};

    for (int i{}; i < n; i++){
        while(to_delete > 0 && first_point != nullptr && first_point -> item_value < key[i]){
            deleteItem(first_point);
            to_delete--;
        }
        add(key[i], first_point);
    }

    while(to_delete > 0){
        deleteItem(first_point);
        to_delete--;
    }

    listItem* answer{nullptr};
    while(first_point != nullptr){
        listItem* temp = first_point;
        first_point = temp -> pointer_to_next_item;
        temp -> pointer_to_next_item = answer;
        answer = temp;
    }

    while(answer != nullptr){
        std::cout << answer -> item_value;
        deleteItem(answer);
    }
    std::cout << '\n';
}