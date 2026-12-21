# Design notes

## Milestone 1: stdin REPL (20 Dec 2026)
1. `std::unordered_map`: used this instead of `std::map` since lookups are O(1) on average compared to O(logn) and ordering of keys are not a concern. In the worst case, lookups are O(n) when many keys collide in the same bucket. You would use std::map when you need keys to be sorted or need range queries.

2. Using `find()` instead of `count()` and `operator[]` / `contains()`. One lookup instead of two and operator[] will silently insert a missing key.

3. `getline()` with `std::istringstream`. Reading line by line stops gracefully on EOF. However, values cannot contain spaces which is a limiting feature for now.

4. Casting to unsigned char for `std::toupper`. toupper takes in an int so passing in a signed char that has a negative value such as a non-ascii character is undefined behaviour. 

5. args_read boolean flag checks if no keys were given or keys were given but was not in storage. This flag is needed because both cases end with count == 0.

### Known Limits
- Single Threaded
- No saving to disk 
- No spaces in values

## Milestone 2: Split store from commands (20 Dec 2026)
1. Separating store from parsing. Refactored the code so a class (`KVStore`) now holds the data and `get()/set()/del()` functions. handle_* are free functions that do the parsing and checks. I made this decision because it will make it easier to add the network layer as it only changes the I/O layer.

2. Handlers return strings instead of printing. The reply can go to `std::cout` for now, and later into sockets. Furthermore, strings are easy to test.

3. Used `std::optional` for `KVStore::get()` since a missing key is not an error so we return empty / std::nullopt instead of a sentinel value like an empty string. An empty string could even be the actual value. 

4. returning a copy, not a reference. A reference to the map could dangle once the key is deleted. 

5. Pass by value and `std::move` in `KVStore::set()`. In `KVStore::set()` we pass in by value and not `const&` since the caller decides between copying and moving so there is at most one copy and none when given a temporary such as a literal or `std::move()`.
Furthermore, we use `std::move` on the key and value parameters when inserting into the store because it is cheaper than copying and they are not used after the insertion. 

6. `KVStore::get()` does not modify the store so it is a `const` function. `const std::string&` parameters for read-only keys. 

7. Passing in KVStore by reference and not using a global. If we passed in KVStore by value, handlers would receive a copy of it and so any modifications made to a copy will not reflect on the original and the changes will not show. A global variable would technically work but global variables in general are not recommended. In this case we want the functions' dependencies to be visible in their parameters and tests to be able to use their own store.

8. `KVStore::del()` returns `bool` and the handler counts the results. Store simply checks if the key exists and the handler returns reply format.

9. No constructor needed since the default implied one is sufficient. 
