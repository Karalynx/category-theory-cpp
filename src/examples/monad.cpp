#include <iostream>
#include "vector_impl.h"

Function<double, std::vector<double>> discount =
    [](double price)
{
    if (price < 60)
        return std::vector<double>{};

    if (price >= 90)
        return std::vector<double>{price * 0.8};

    return std::vector<double>{price};
};

Function<double, std::vector<double>> shipping =
    [](double price)
{
    if (price >= 100)
        return std::vector<double>{price};

    return std::vector<double>{price + 10};
};

int main(void) {
    std::vector<double> prices = {50, 75, 90, 100};

    std::vector<double> new_prices = Monad<std::vector>::bind(
        Monad<std::vector>::bind(
            prices,
            discount
        ),
        shipping
    );

    for (auto price : new_prices) {
        std::cout << price << " ";
    }

    return 0;
}