#include <iostream>
#include <vector>

void filter_v(const std::vector<double>& vin, double t, std::vector<double>& vout) {
    vout.clear();

    for (int i = 0; i < vin.size(); i++) {
        if (vin[i] < t) {
            vout.push_back(vin[i]);
        }
    }
}

int main() {
    int n;
    double t;
    std::vector<double> v;
    
    std::cout << "how many elements do you want in a vector? ";
    std::cin >> n;

    for (int i = 0; i < n; i++) {
        double element;
        std::cin >> element;
        v.push_back(element);

    }

    std::cout << "enter t: " << "";
    std::cin >> t;

    std::vector<double> result;
    filter_v(v, t, result);

    std::cout << "values less than " << t << ": ";
    for (int i = 0; i < result.size(); i++) {
        std::cout << result[i]<< " ";

    }
    std::cout << std::endl;

}