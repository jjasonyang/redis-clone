#include "commands.h"

#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <algorithm>

int main() {
    auto store = KVStore{};
    auto line = std::string{};

    while (std::getline(std::cin, line)) {
        auto args = std::istringstream{line};
        auto command = std::string{};
        args >> command;

        std::ranges::transform(command, command.begin(), [](unsigned char c) {
            return static_cast<char>(std::toupper(c));
        });

        if (command.empty()) {
            continue;
        }

        auto res = std::string{};
        
        if (command == "GET") {
            res = handle_get(store, args);
        } else if (command == "SET") {
            res = handle_set(store, args);
        } else if (command == "DEL") {
            res = handle_del(store, args);
        } else {
            res = "error: unknown command";
        }

        std::cout << res << "\n";
    }
}