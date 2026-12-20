#include "commands.h"

#include <string>
#include <utility>

std::string handle_get(const KVStore& store, std::istringstream& args) {
    auto key = std::string{};
    auto extra = std::string{};

    if (!(args >> key)) {
        return "error: missing argument 'key'";
    }

    if (args >> extra) {
        return "error: too many arguments";
    }

    return store.get(key).value_or("(nil)");
}

std::string handle_set(KVStore& store, std::istringstream& args) {
    auto key = std::string{};
    auto value = std::string{};
    auto extra = std::string{};

    if (!(args >> key)) {
        return "error: missing argument 'key'";
    }

    if (!(args >> value)) {
        return "error: missing argument 'value'";
    }

    if (args >> extra) {
        return "error: too many arguments";
    }

    store.set(std::move(key), std::move(value));
    return "OK";
}

std::string handle_del(KVStore& store, std::istringstream& args) {
    auto key = std::string{};
    auto args_read = false;
    auto count = 0uz;

    while (args >> key) {
        args_read = true;
        count += store.del(key);
    }

    if (!args_read) {
        return "error: missing argument 'key'";
    }

    return std::to_string(count);
}