/*
왕비를 피해 일곱 난쟁이들과 함께 평화롭게 생활하고 있던 백설공주에게 위기가 찾아왔다. 일과를 마치고 돌아온 난쟁이가 일곱 명이 아닌 아홉 명이었던 것이다.

아홉 명의 난쟁이는 모두 자신이 "백설 공주와 일곱 난쟁이"의 주인공이라고 주장했다. 뛰어난 수학적 직관력을 가지고 있던 백설공주는, 
다행스럽게도 일곱 난쟁이의 키의 합이 100이 됨을 기억해 냈다.

아홉 난쟁이의 키가 주어졌을 때, 백설공주를 도와 일곱 난쟁이를 찾는 프로그램을 작성하시오.
---

아홉 개의 줄에 걸쳐 난쟁이들의 키가 주어진다. 주어지는 키는 100을 넘지 않는 자연수이며, 
아홉 난쟁이의 키는 모두 다르며, 가능한 정답이 여러 가지인 경우에는 아무거나 출력한다.

---
일곱 난쟁이의 키를 오름차순으로 출력한다. 일곱 난쟁이를 찾을 수 없는 경우는 없다.
*/

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;



vector<int> get_input() {
    vector <int> height(9);

    for (int i = 0; i < 9; i++) {
        cin >> height[i];
    }

    return height;
}

void print_output(vector<int> &height) {
    for (int h : height) {
        cout << h << endl;
    }
}

vector<int> sort_height(vector<int> &height) {

    int total = 0;
    vector<int> target_height;

    for (int h : height)
        total += h;

    for (int i; i < 9; i++) {
        for (int j=i+1; j<9; j++) {
            if (total - height[i] - height[j] == 100) {

                for (int k=0; k<9; k++) {
                    if (k!=i && k!=j) {
                        target_height.push_back(height[k]);
                    }
                }
            }
        }

    }

    sort(target_height.begin(), target_height.end());

    return target_height;
}




int main() {
    // input
    vector<int> height = get_input();
    vector<int> target_hegiht(7);

    target_hegiht = sort_height(height);

    print_output(target_hegiht);
    return 0;

}

