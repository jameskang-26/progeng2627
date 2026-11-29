#include <iostream>
#include <vector>

int main() {
    std::vector<int> v;
    int n, tmp, t;

    std::cout << "how many numbers do you want to enter? " << std::endl;
    std::cin >> n;

    for (int i = 0; i < n; i++) {
        std::cout << "enter a number: " << std::endl;
        std::cin >> tmp;
        v.push_back(tmp);

    }

    std::cout << "enter t: " << std::endl;
    std::cin >> t;

    for (int i = 0; i < v.size(); i++) {
        if (v[i] < t) {
            std::cout << v[i] << std::endl;
        }
    }
}