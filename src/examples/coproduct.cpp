#include <iostream>
#include <variant>
#include "../framework.h"

using ParseSuccess = std::pair<int, std::string>;
enum class ParseError {
    InvalidArgument,
    OutOfRange
};
using ParseResult = std::variant<ParseSuccess, ParseError>;

Function<ParseSuccess, ParseResult> make_success =
    [](ParseSuccess result)
{
    return ParseResult{ std::in_place_index<0>, result };
};
Function<ParseError, ParseResult> make_error =
    [](ParseError error)
{
    return ParseResult{ std::in_place_index<1>, error };
};

Function<std::string, ParseResult> parse =
    [](const std::string& input)
{
    try
    {
        std::size_t pos;
        int value = std::stoi(input, &pos);
        return make_success({value, input.substr(pos)});
    }
    catch (const std::invalid_argument&)
    {
        return make_error(ParseError::InvalidArgument);
    }
    catch (const std::out_of_range&)
    {
        return make_error(ParseError::OutOfRange);
    }
};

template<typename C>
Function<ParseResult, C> branch(
    Function<ParseSuccess, C> f,
    Function<ParseError, C> g
)
{
    return [f, g](const ParseResult& value) -> C {
        if (std::holds_alternative<ParseSuccess>(value)) {
            return f(std::get<ParseSuccess>(value));
        }

        return g(std::get<ParseError>(value));
    };
}


int main(void) {
    Function<ParseSuccess, std::string> success =
        [](const ParseSuccess& result)
    {
        return "Success";
    };
    Function<ParseError, std::string> error =
        [](ParseError error)
    {
        return "Error";
    };

    auto show_result = branch(success, error);
    auto r1 = compose(show_result, parse)("123abc");
    auto r2 = compose(show_result, parse)("abc123");

    std::cout << r1 << "\n" << r2;

    return 0;
}