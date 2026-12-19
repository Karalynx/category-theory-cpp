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

int main(void) {
    Event event = make_event(3)(14);
    
    uint8_t weekday = get_weekday(event);
    uint8_t hour = get_hour(event);

    std::cout << "Weekday: " << static_cast<int>(weekday) << "\n";
    std::cout << "Hour: " << static_cast<int>(hour);

    return 0;
}