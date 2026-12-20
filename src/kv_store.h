#pragma once

#include <unordered_map>
#include <optional>
#include <string>

class KVStore {
public:
    std::optional<std::string> get(const std::string& key) const;
    void set(std::string key, std::string value);
    bool del(const std::string& key);

private:
    std::unordered_map<std::string, std::string> storage_;
};
