#pragma once
#include "kv_store.h"

#include <sstream>
#include <string>

std::string handle_get(const KVStore& store, std::istringstream& args);
std::string handle_set(KVStore& store, std::istringstream& args);
std::string handle_del(KVStore& store, std::istringstream& args);