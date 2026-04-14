#include <iostream>
#include <vector>
#include <string>
#include "core_numeric.h"

using namespace core_numeric;

int main() {

    std::vector<int> v1{1,2,3,4};
    std::vector<double> v2{1.5, 2.5, 3.5};

    std::cout << "Sum int: " << sum(v1) << std::endl;
    std::cout << "Mean double: " << mean(v2) << std::endl;
    std::cout << "Variance double: " << variance(v2) << std::endl;
    std::cout << "Max double: " << max(v2) << std::endl;

    auto tr = transform_reduce(v2, [](double x) {
        return x * x;
    });

    std::cout << "Transform reduce: " << tr << std::endl;

    std::cout << "Sum variadic: " << sum_variadic(1,2,3,4) << std::endl;
    std::cout << "Mean variadic: " << mean_variadic(1.0,2.0,3.0) << std::endl;
    std::cout << "Variance variadic: " << variance_variadic(1.0,2.0,3.0) << std::endl;
    std::cout << "Max variadic: " << max_variadic(1,5,3,9,2) << std::endl;

    std::vector<std::string> vs{"a","b","c"};

    // sum(vs); // ERROR: El string no cumple Addable
    // mean(vs); // ERROR: El string no cumple Divisible
    // variance(vs); // ERROR: El string no cumple operaciones aritméticas
    // max(vs) ; // ERROR: El string no cumple Comparable

    return 0;
}
