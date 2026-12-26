#include <iostream>
#include "../framework.h"

enum class Temperature {
    Cold,
    Mild,
    Hot
};

Function<double, Temperature> classify =
    [](double value)
{
    if (value < 5) {
        return Temperature::Cold;
    }
    else if (value > 25) {
        return Temperature::Hot;
    }

    return Temperature::Mild;
};
Function<Temperature, std::string> temperature_to_string =
    [](const Temperature& temp)
{
    switch (temp) {
        case Temperature::Cold:
            return "Cold";
        case Temperature::Hot:
            return "Hot";
        default:
            return "Mild";
    }
};

enum class Clothing {
    Jacket,
    Sweater,
    TShirt
};

Function<Temperature, Clothing> recommended =
    [](Temperature temp)
{
    switch (temp) {
        case Temperature::Cold:
            return Clothing::Jacket;
        case Temperature::Mild:
            return Clothing::Sweater;
        default:
            return Clothing::TShirt;
    }
};
Function<Clothing, std::string> clothing_to_string =
    [](const Clothing& clothing)
{
    switch (clothing) {
        case Clothing::Jacket:
            return "Jacket";
        case Clothing::Sweater:
            return "Sweater";
        default:
            return "T-Shirt";
    }
};

int main(void) {
    auto clothing = compose(recommended, classify);
    Clothing result = clothing(5.0);

    std::cout << clothing_to_string(result) << "\n\n";


    auto left = compose(clothing_to_string, compose(recommended, classify));
    auto right = compose(compose(clothing_to_string, recommended), classify);
    
    std::cout << left(5.0) << " = " << right(5.0) << "\n\n";


    std::cout << clothing_to_string(ident<Clothing>()(Clothing::Sweater)) << "\n";

    
    Temperature result1 = compose(ident<Temperature>(), classify)(5.0);
    Temperature result2 = compose(classify, ident<double>())(5.0);

    std::cout << temperature_to_string(result1) << " = " << temperature_to_string(result2);

    return 0;
}