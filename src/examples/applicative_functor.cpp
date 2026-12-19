#include <iostream>
#include "vector_impl.h"

struct User {
    std::string name;
    int age;
};

auto make_user = Function<std::string, Function<int, User>>{
    [](std::string name) {
        return [name](int age) {
            return User{name, age};
        };
    }
};

int main(void) {
    std::vector<std::string> names{
        "Alice", "Bob", "Charlie"
    };
    std::vector<int> ages{
        16, 18, 25, 65
    };

    std::vector<User> users = Applicative<std::vector>::apply(
        Applicative<std::vector>::apply(
            Applicative<std::vector>::pure(make_user),
            names
        ),
        ages
    );

    for (auto user : users) {
        std::cout << user.name << " " << user.age << "\n";
    }

    return 0;
}