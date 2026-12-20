#include "kv_store.h"

#include <optional>

std::optional<std::string> KVStore::get(const std::string& key) const {
    auto it = storage_.find(key);
    
    if (it == storage_.end()) {
        return std::nullopt;
    }

    return it->second;
}

void KVStore::set(std::string key, std::string value) {
    storage_[std::move(key)] = std::move(value);
}

bool KVStore::del(const std::string& key) {
    return storage_.erase(key) > 0;
}
