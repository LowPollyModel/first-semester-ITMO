#include <iostream>
using namespace std;

int main(){
    int n;
    int ans = 0;
    cin >> n;
    int arr[n];
    for (int i = 0; i < n; ++i){
        cin >> arr[i];
    }
    
    for (int i = 1; i < n; i++){ 
        int j = i;
        while (j > 0){
            if (arr[j] < arr[j-1]){
                int temp = arr[j];
                arr[j] = arr[j-1];
                arr[j-1] = temp;
                ans++;
                j--;
            }
            else {
                ans++;
                break;
            }
        }
    }
    cout << ans << endl;
}