#include <iostream>
#include "vector_impl.h"

Function<double, double> discount =
    [](double price)
{
    return price * 0.9;
};

int main(void) {
    std::vector<double> prices = {
        50.0, 75.0, 100.0
    };

    auto discounted = Functor<std::vector>::fmap(
        discount,
        prices
    );

    for (auto val : discounted) {
        std::cout << val << " ";
    }

    return 0;
}