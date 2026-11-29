#include <iostream>
#include <vector>

int min_vector_element (const std::vector<double>& vin) {

    if (vin.size() == 0) {
        return -1;

    }

    int min_index = 0;

    for (int i = 1; i < vin.size(); i++) {
        if (vin[i] < vin[min_index]) {
            min_index = i;
        }
    }

    return min_index;
}

int main() {

   std::vector<double>v;
   int n;
   double tmp; 

   std::cout << "how many elements do you want to enter?: " << std::endl;
   std::cin >> n;

   for (int i = 0; i < n; i++) {
    std::cout << "enter element" << i+1 <<": " << std::endl;
    std::cin >> tmp;
    v.push_back(tmp);

   }

   std::cout << "the index of the minimum element: " << min_vector_element(v) << std::endl;
   
}