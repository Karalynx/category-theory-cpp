#include <iostream>
#include <cstdint>
#include "../../framework.h" 
    
using Event = uint8_t;

Function<uint8_t, Function<uint8_t, Event>> make_event =
    [](uint8_t weekday)
{
    return Function<uint8_t, Event>(
        [weekday](uint8_t hour) {
            return (weekday << 5) | hour;
        }
    );
};
Function<Event, uint8_t> get_weekday =
    [](const Event& event)
{
    return event >> 5;
};
Function<Event, uint8_t> get_hour =
    [](const Event& event)
{
    return event & 0x1F;
};

template<typename X>
Function<X, Event> product(
    Function<X, uint8_t> f,
    Function<X, uint8_t> g
)
{
    return [f, g](X x) {
        return (f(x) << 5) | g(x);
    };
}

int main(void) {
    Event event = make_event(3)(14);
    
    uint8_t weekday = get_weekday(event);
    uint8_t hour = get_hour(event);

    std::cout << "Weekday: " << static_cast<int>(weekday) << "\n";
    std::cout << "Hour: " << static_cast<int>(hour) << "\n\n";


    auto product_result = product(ident<uint8_t>(), ident<uint8_t>())(5);
    std::cout << "Weekday: " << static_cast<int>(get_weekday(product_result)) << "\n";
    std::cout << "Hour: " << static_cast<int>(get_hour(product_result));

    return 0;
}