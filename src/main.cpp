#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <algorithm>

int main() {
    auto storage = std::unordered_map<std::string, std::string>{};
    auto line = std::string{};

    while (std::getline(std::cin, line)) {
        auto args = std::istringstream{line};
        auto command = std::string{};
        args >> command;
        std::ranges::transform(command, command.begin(), [](unsigned char c) {
            return static_cast<char>(std::toupper(c));
        });

        if (command == "GET") {
            auto key = std::string{};
            auto extra = std::string{};

            if (!(args >> key)) {
                std::cout << "error: missing argument 'key'\n";
                continue;
            }

            if (args >> extra) {
                std::cout << "error: too many arguments\n";
                continue;
            }

            auto it = storage.find(key);

            if (it == storage.end()) {
                std::cout << "(nil)\n";
                continue;
            }

            std::cout << it->second << "\n";
        } else if (command == "SET") {
            auto key = std::string{};
            auto value = std::string{};
            auto extra = std::string{};

            if (!(args >> key)) {
                std::cout << "error: missing argument 'key'\n";
                continue;
            }

            if (!(args >> value)) {
                std::cout << "error: missing argument 'value'\n";
                continue;
            }

            if (args >> extra) {
                std::cout << "error: too many arguments\n";
                continue;
            }

            storage[key] = value;
            std::cout << "OK\n";
        } else if (command == "DEL") {
            auto key = std::string{};
            auto args_read = false;
            auto count = 0uz;

            while (args >> key) {
                args_read = true;
                count += storage.erase(key);
            }

            if (!args_read) {
                std::cout << "error: missing argument 'key'\n";
                continue;
            }

            std::cout << count << "\n";
        } else {
            std::cout << "unknown command\n";
        }
    }
}