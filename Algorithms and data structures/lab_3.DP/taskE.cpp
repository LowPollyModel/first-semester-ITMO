#include <iostream>
#include <cmath>

void fromIdToProfReversed(int* prof_behind, int n, int prof_idx){
    int profile{};
    int i = n;
    while(prof_idx > 0){
        prof_behind[--n] = prof_idx % 3;
        prof_idx /= 3;
    }
}

int fromProfToId(int* prof, int len){
    int id{};
    int k = 0;
    for (int i = 0; i < len; i++){
        id = prof[i] + id * 3;
    }
    return id;
}

void nextProfile(int* prof_behind, int* cur_prof, int n){
    for (int i{}; i < n; i++){
        if (prof_behind[i] > 1){
            cur_prof[i] = 1;
        }
        else{
            cur_prof[i] = 0;
        }
    }  
}

void perebor_rucking(int* cur_prof, int* next_prof, long long* rasklad, int prof_count , long long znachenie_po_idx , int stolbec ,int n, int i){
    for (int k{0}; k < n; k++){
        if(cur_prof[k] == 0){
            if(k + 2 < n && cur_prof[k+1] == 0 && cur_prof[k+2] == 0){
                cur_prof[k] = cur_prof[k+1] = cur_prof[k+2] = 3;
                perebor_rucking(cur_prof, next_prof, rasklad, prof_count, znachenie_po_idx ,stolbec, n, i);
                cur_prof[k] = cur_prof[k+1] = cur_prof[k+2] = 0;
                }
            if(i + 2 <= stolbec){
                cur_prof[k] = 3;
                next_prof[k] = 2;
                perebor_rucking(cur_prof, next_prof, rasklad, prof_count, znachenie_po_idx ,stolbec, n, i);
                cur_prof[k] = 0;
                next_prof[k] = 0;
            }

            return;
        }
    }
    rasklad[i * prof_count + fromProfToId(next_prof, n)] += znachenie_po_idx; 
}

void hate_ruching_domino_xill_the_pitch_who_made_it_pls(int n, int stolbec){
    int profile_count = std::pow(3, n);
    long long* raskladi_taro_no_just_domito = new long long[(stolbec+1) * profile_count]{};
    raskladi_taro_no_just_domito[0] = 1;

    for (int i{1}; i <= stolbec; i++){
        for (int j{0}; j < profile_count; j++){
            int rasklad_idx = (i-1) * profile_count + j;

            if (raskladi_taro_no_just_domito[rasklad_idx] != 0){
                int* cur_prof = new int[n]{};
                int* next_prof = new int[n]{};

                fromIdToProfReversed(cur_prof, n, j);
                nextProfile(cur_prof, next_prof, n);

                perebor_rucking(cur_prof, next_prof, raskladi_taro_no_just_domito, profile_count, raskladi_taro_no_just_domito[rasklad_idx], stolbec, n, i);
                delete[] cur_prof;
                delete[] next_prof;
            }
        }
    }
    std::cout << raskladi_taro_no_just_domito[stolbec * profile_count];
    delete[] raskladi_taro_no_just_domito;
}


int main(){
    int n, m;
    std::cin >> n >> m;

    hate_ruching_domino_xill_the_pitch_who_made_it_pls(n, m);
    return 0;
}