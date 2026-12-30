#include <iostream>

int getMax(int arg1, int arg2){
    if(arg1 >= arg2)
        return arg1;
    return arg2;
}

int findMaxSubstring(int* argv1, int* argv2, int n, int m, int* lenthData){
    for (int i{}; i <= n; i++){
        for (int j{}; j <= m; j++){
            int curPos = i*(m+1) + j;

            if (i == 0 || j == 0){
                lenthData[curPos] = 0;
                continue;
            }

            int leftPos = i*(m+1) + (j-1);
            int upPos = (i-1)*(m+1) + j;
            int diagPos = (i-1)*(m+1) + (j-1);

            if (argv1[i-1] == argv2[j-1]){
                lenthData[curPos] = lenthData[diagPos] + 1;
            }
            else{
                lenthData[curPos] = getMax(lenthData[leftPos], lenthData[upPos]);
            }
        }
    }
    return lenthData[n*(m+1) + m];
}


int main(){
    int n;
    std::cin >> n;
    int* argv1 = new int[n];
    for (int i = 0; i < n; i++){
        std::cin >> argv1[i];
    }

    int m;
    std::cin >> m;
    int* argv2 = new int[m];
    for (int i = 0; i < m; i++){
        std::cin >> argv2[i];
    }

    int* lenthData = new int[(m+1)*(n+1) + m+1]{};
    int ans = findMaxSubstring(argv1, argv2, n, m, lenthData);
    std::cout << ans;

    delete[] argv1;
    delete[] argv2;
    delete[] lenthData;
    return 0;
}