#include <algorithm>
#include <iostream>
#include <string>

struct request {
    int x{};
    std::string cmd{};
};

struct node{
    node* left_node = nullptr;
    node* parent_node = nullptr;
    node* right_node = nullptr;

    int x{};
    int left_depth{};
    int right_depth{};
    unsigned int size{1};
    int deep(){
        return std::max(left_depth, right_depth)+1;
    }

    explicit node(int key) : x(key) {}

    ~node(){
        if (left_node != nullptr)
            delete left_node;
        if (right_node != nullptr)
            delete right_node;
    }

    node(const node&) = delete;
    node& operator=(const node&) = delete;
};

node* getParent(node* start_node, node* child){
    node* main_node = start_node;
    while ((main_node->x < child->x && main_node->right_node != nullptr) 
    ||     (main_node->x > child->x && main_node->left_node != nullptr)){
        if (main_node->x < child->x){
            main_node = main_node->right_node;
        }
        else{
            main_node = main_node->left_node;
        }
    }
    return main_node;
}

void updateDepth(node* current){
    unsigned int left_size = current->left_node == nullptr ? 0 : current->left_node->size;
    unsigned int right_size = current->right_node == nullptr ? 0 : current->right_node->size;

    current->size = left_size + right_size + 1;
    current->left_depth = current->left_node == nullptr ? 0 : current->left_node->deep();
    current->right_depth = current->right_node == nullptr ? 0 : current->right_node->deep();
}

void leftRotate(node* parent){
    node* central = parent->right_node->left_node;
    node* right_child = parent->right_node;
    node* up_parent = parent->parent_node;

    if (central != nullptr)
        central->parent_node = parent;
    parent->right_node = central;

    right_child->left_node = parent;
    parent->parent_node = right_child;
    right_child->parent_node = up_parent;

    if (up_parent != nullptr){
        if (up_parent->left_node == parent){
            up_parent->left_node = right_child;
        }
        else{
            up_parent->right_node = right_child;
        }
    }

    updateDepth(parent);
    updateDepth(right_child);
}

void rightRotate(node* parent){
    node* central = parent->left_node->right_node;
    node* left_child = parent->left_node;
    node* up_parent = parent->parent_node;

    if(central != nullptr)
        central->parent_node = parent;
    parent->left_node = central;

    left_child->right_node = parent;
    parent->parent_node = left_child;
    left_child->parent_node = up_parent;
    
    if (up_parent != nullptr){
        if (up_parent->left_node == parent){
            up_parent->left_node = left_child;
        }
        else{
            up_parent->right_node = left_child;
        }
    }

    updateDepth(parent);
    updateDepth(left_child);
}

void checkTreeStatus(node* parent, node*& root){
    node* problemNode = parent;
    while (problemNode != nullptr){
        updateDepth(problemNode);
        int problem_balance = (problemNode->left_depth - problemNode->right_depth);

        if (problem_balance == 2){
            int right_balance = problemNode->left_node->right_depth;
            int left_balance = problemNode->left_node->left_depth;

            if (left_balance < right_balance){
                leftRotate(problemNode->left_node);
            }
            rightRotate(problemNode);
        }
        else if (problem_balance == -2){
            int right_balance = problemNode->right_node->right_depth;
            int left_balance = problemNode->right_node->left_depth;

            if (left_balance > right_balance){
                rightRotate(problemNode->right_node);
            }
            leftRotate(problemNode);
        }
        problemNode = problemNode->parent_node;
    }

    while (root != nullptr && root->parent_node != nullptr){
        root = root->parent_node;
    }
}

node* findNode(int k, node* root){
    node* current = root;
    while (current != nullptr){
        if (current->x > k){
            current = current->left_node;
        }
        else if (current->x < k){
            current = current->right_node;
        }
        else{
            return current;
        }
    }
    return nullptr;
}

node* findNext(node* root, int k){
    node* candidate = nullptr;
    node* current = root;
    while (current != nullptr){
        if (current->x > k){
            candidate = current;
            current = current->left_node;
        }
        else{
            current = current->right_node;
        }
    }
    return candidate;
}

node* findPrev(node* root, int k){
    node* candidate = nullptr;
    node* current = root;

    while (current != nullptr){
        if (current->x >= k){
            current = current->left_node;
        }
        else{
            candidate = current;
            current = current->right_node;
        }
    }
    return candidate;
}

void Delite(node* start, int k, node*& root){
    if (start == nullptr)
        return;

    if (start->left_node != nullptr && start->right_node != nullptr){
        node* swapping = findPrev(start, k);
        start->x = swapping->x;
        start = swapping;
    }

    node* parent = start->parent_node;
    node* child = start->left_node;
    if (child == nullptr)
        child = start->right_node;

    if (parent == nullptr){
        root = child;
    }
    else if (parent->left_node == start){
        parent->left_node = child;
    }
    else{
        parent->right_node = child;
    }

    if (child != nullptr)
        child->parent_node = parent;

    start->left_node = nullptr;
    start->right_node = nullptr;
    delete start;

    checkTreeStatus(parent, root);
}

int main(){
    node* root = nullptr;
    request input_req;

    while (std::cin >> input_req.cmd >> input_req.x){
        request req = input_req;

        if (req.cmd == "insert"){
            if (root == nullptr){
                root = new node(req.x);
                continue;
            }
            node* child = new node(req.x);
            node* parent = getParent(root, child);

            if (parent->x > child->x){
                parent->left_node = child;
            }
            else if (parent->x < child->x){
                parent->right_node = child;
            }
            else{
                delete child;
                continue;
            }

            child->parent_node = parent;
            checkTreeStatus(parent, root);
        }
        else if (req.cmd == "exists"){
            int k = req.x;

            if (findNode(k, root) != nullptr){
                std::cout << "true" << '\n';
            }
            else{
                std::cout << "false" << '\n';
            }
        }
        else if(req.cmd == "next"){
            int k = req.x;

            node* next = findNext(root, k);
            if (next != nullptr){
                std::cout << next->x << '\n';
            }
            else{
                std::cout << "none" << '\n';
            }
        }
        else if(req.cmd == "prev"){
            int k = req.x;

            node* prev = findPrev(root, k);
            if (prev != nullptr){
                std::cout << prev->x << '\n';
            }
            else{
                std::cout << "none" << '\n';
            }
        }
        else if(req.cmd == "delete"){
            int k = req.x;
            node* start = findNode(k, root);

            Delite(start, k, root);
        }
        else{
            std::cerr << "Не то ввели, господа!";
            std::exit(1);
        }
    }
    
    delete root;
    return 0;
}