#include <iostream>
#include <vector>

int main() {
    std::vector<int> v;
    int n, tmp, s;
    int count = 0;

    std::cout << "how many numbers do you wnat to enter?: " << std::endl;
    std::cin >> n;

    for (int i = 0; i < n; i++) {
        std::cout << "enter a number: " << std::endl;
        std::cin >>tmp;
        v.push_back(tmp);

    }
    std::cout << "which number do you want to search for?: " << std::endl;
    std::cin >> s;

    for (int i = 0; i < v.size(); i++) {
        if (v[i] == s) {
            count ++;
        }
    }
    std::cout << "number of occurrences: " << count << std::endl;
}