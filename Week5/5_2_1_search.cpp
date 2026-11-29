#include <iostream>
#include <vector>

int search_vector(int n, const std::vector<int>& vin) {

    for (int i = 0; i< vin.size(); i++) {

        if (vin[i] == n) {
            return i;

        }
    }

    return -1;

}

int main() {
    std::vector<int> v {4, 9, 7, 3, 7};

    std::cout << (search_vector(7, v)) << std::endl;
    std::cout << (search_vector(4, v)) << std::endl;

    v = {};
    std::cout << (search_vector(4, v)) << std::endl;
    
}