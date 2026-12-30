#include <iostream>
#include <string>
#include <vector>

uint getSize(int x){
    uint size{0};
    
    if (x == 0){
        return 1;
    }

    while (x > 0){
        size++;
        x/=10;
    }

    return size;
}

struct node{
    uint x{};

    uint left_border{};
    uint right_border{3'999'999'999};

    node* left_child = nullptr;
    node* right_child = nullptr;

    uint size{0};
    int left_padding{0};

    uint floor{1};

    explicit node(uint x) : x(x){};

    ~node(){
        delete left_child;
        delete right_child;
    }

    node(const node&) = delete;
    node& operator=(const node&) = delete;
};

void addToBST(node* root, uint n, uint& max_floor){
    node* current_node = root;
    node* new_node = new node(n);

    while (true){
        

        if(n < current_node->x && new_node->x < new_node->right_border){
            new_node->right_border = current_node->x;

            if (current_node->left_child == nullptr){
                current_node->left_child = new_node;
                new_node->floor = current_node->floor + 1;

                if(new_node->floor > max_floor){
                    max_floor = new_node->floor;
                }

                return;
            }
            else{
                current_node = current_node->left_child;
                new_node->floor = current_node->floor + 1;
            }
            
        }
        else if(n > current_node->x && new_node->x > new_node->left_border){
            new_node->left_border = current_node->x;

            if (current_node->right_child == nullptr ){
                current_node->right_child = new_node;
                new_node->floor = current_node->floor + 1;

                if(new_node->floor > max_floor){
                    max_floor = new_node->floor;
                }

                return;
            }
            else{
                current_node = current_node->right_child;
                new_node->floor = current_node->floor + 1;
            }
        }
        else{
            delete new_node;

            return;
        }
    }
}

uint getTotalPadding(node* node, uint total_left_padding = 0){
    uint size = getSize(node->x);
    uint left_padding{total_left_padding};
    uint right_padding{0};
    
    node->size = size;

    if (node->left_child != nullptr){
        left_padding += getTotalPadding(node->left_child, total_left_padding);
    }

    node->left_padding = left_padding;

    if (node->right_child != nullptr){
        right_padding += getTotalPadding(node->right_child, left_padding + size);
    }

    return (left_padding - total_left_padding) + size + right_padding;
}

void addToMap(node* root, std::vector<std::string>& map){
    if (root == nullptr)
        return;

    uint left_pad = root->left_padding;
    uint floor = root->floor;

    std::string& line = map[floor-2];

    if(line.size() <= left_pad){
        uint true_pad = left_pad - line.size();
        line.append(true_pad, ' ');
        line += std::to_string(root->x);
    }

    if (root->left_child != nullptr){
        addToMap(root->left_child, map);
    }
    if (root->right_child != nullptr){
        addToMap(root->right_child, map);
    }
}

int main(){
    node* root = nullptr;
    bool first_node{true};

    uint max_floor{1};
    uint n;

    while(std::cin >> n){
        if (first_node){
            root = new node(n);
            first_node = false;
            continue;
        }
        addToBST(root, n, max_floor);
    }

    root->size = getSize(root->x);

    if (root->left_child != nullptr)
        root->left_padding = getTotalPadding(root->left_child);

    if (root->right_child != nullptr)
        int a = getTotalPadding(root->right_child, root->size + root->left_padding);

    std::string first_line;
    first_line.append(root->left_padding, ' ');
    first_line += std::to_string(root->x);
    
    std::vector<std::string> map(max_floor-1);

    addToMap(root->left_child, map);
    addToMap(root->right_child, map);

    std::cout << first_line << '\n';

    for (std::string str : map){
        std::cout << str << '\n';
    }

    delete root;
}