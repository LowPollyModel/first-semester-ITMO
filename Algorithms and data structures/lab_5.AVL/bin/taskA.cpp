#include <iostream>
#include <vector>
#include <algorithm>

int findMaxMinDist(std::vector<int> points, int k, int n){
    int first = points[0];
    int last = points.back();

    int mid_value = (last - first) / (k - 1);

    int min_dist = 0;
    int max_dist = mid_value + 1;

    while (max_dist - min_dist > 1){
        int get_middle_dist = min_dist + (max_dist - min_dist) / 2;
        int total{1};
        int next{first};

        for (int i : points){
            if (i - next >= get_middle_dist){
                total++;
                next = i;
            }
        }

        if (total >= k)
            min_dist = get_middle_dist;
        else
            max_dist = get_middle_dist;
    }
    return min_dist;
}

int main(){
    int n;
    int k;

    std::vector<int> coords;

    std::cin >> n >> k;

    for (int i{}; i < n; i++){
        int a;

        std::cin >> a;

        coords.push_back(a);
    }
    std::sort(coords.begin(), coords.end());

    int ans = findMaxMinDist(coords, k, n);

    std::cout << ans << '\n';
    return 0;
}