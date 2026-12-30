#include <cstdint>
#include <iostream>
using namespace std;
const int MAXN = 1'000'000;  // максимум n по условию
uint32_t arr[MAXN];
uint32_t left_and_right_lists[MAXN];
uint64_t ans = 0;
uint32_t cur = 0;              // текущее значение генератора

// Генератор 24-битных чисел по условию задачи
uint32_t nextRand24(uint32_t a, uint32_t b) {
    // 32-битные переполнения (uint32_t автоматически усекает до 2^32)
    cur = cur * a + b;
    return cur >> 8;  // берём старшие 24 бита (сдвиг вправо на 8)
}


void merge(uint32_t arr[], uint32_t l, uint32_t m, uint32_t r){
    uint32_t i = l;
    uint32_t j = m + 1;
    uint32_t k = l;

    while(i <= m && j <= r){
        if (arr[i] <= arr[j]){
            left_and_right_lists[k] = arr[i];
            i++;
        }
        else{
            left_and_right_lists[k] = arr[j];
            ans += m - i + 1;
            j++;
        }
        k++;
    }

    while (i <= m){
        left_and_right_lists[k] = arr[i];
        i++;
        k++;
    }
    while (j <= r){
        left_and_right_lists[k] = arr[j];
        j++;
        k++;
    }

    for (uint32_t idx = l; idx <= r; idx++){
        arr[idx] = left_and_right_lists[idx];
    }
}

void merge_sort(uint32_t arr[], uint32_t l, uint32_t r){
    if (l < r){
        int m = (l+r)/2;
        merge_sort(arr, l, m);
        merge_sort(arr, m+1, r);
        merge(arr, l, m, r);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    uint32_t n, m, a, b;
    cin >> n >> m >> a >> b;
    // Генерируем n элементов
    for (uint32_t i = 0; i < n; i++) {
        uint32_t x = nextRand24(a, b) % m; // получаем 24-битное значение по модулю m
        arr[i] = x;                        // записываем в массив
    }

    merge_sort(arr, 0, n-1);
    cout << ans << endl;
    // Далее используйте arr[0..n-1] для подсчёта инверсий
}