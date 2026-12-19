#include <iostream>
#include "../../framework.h"

using ParseResult = std::pair<int, std::string>;

Function<std::string, ParseResult> parse =
    [](const std::string& input)
{
    std::size_t pos;
    int value = std::stoi(input, &pos);
    return ParseResult{value, input.substr(pos)};
};

Function<ParseResult, int> first =
    [](const ParseResult& result)
{
    return result.first;
};
Function<ParseResult, std::string> second =
    [](const ParseResult& result)
{
    return result.second;
};

template<typename X>
Function<X, ParseResult> product(
    Function<X, int> f,
    Function<X, std::string> g
)
{
    return [f, g](X x) {
        return ParseResult{f(x), g(x)};
    };
}

int main(void) {
    ParseResult parse_res = parse("123abc");

    std::cout << parse_res.first << " " << parse_res.second << "\n";

    Function<int, int> f = [](int x) { return x; };
    Function<int, std::string> g = [](int x) { return std::to_string(x); };
    ParseResult product_result = product(f, g)(5);

    std::cout << product_result.first << " " << product_result.second;

    return 0;
}