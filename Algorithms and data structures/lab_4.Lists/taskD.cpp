#include <iostream>
#include <iomanip>

double getNextNum(double h1, double h2){
    double h3 = 2 * h2 - h1 + 2;
    return h3;
}

double findB(double h1, double h2, int n){
    double h3{};

    for (int i{}; i < n - 2; i++){
        h3 = getNextNum(h1, h2);
        
        if (h3 <= 0){
            return -1;
        }

        h1 = h2;
        h2 = h3;
    }
    return h3;
}

int main(){
    int n;
    double A;

    std::cin >> n >> A;

    double second_lamp;
    double left = A;
    double right = 0;
    double minB{};

    for (int i{}; i < 50; i++){
        second_lamp = right + (left - right) / 2;

        minB = findB(A, second_lamp, n);

        if (minB == -1){
            right = second_lamp;
        }
        else{
            left = second_lamp;
        }
    }
    minB = findB(A, left, n);

    std::cout << std::fixed << std::setprecision(2) << minB << '\n';
}