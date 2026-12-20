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

