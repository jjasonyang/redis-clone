# redis-clone

A Redis-like in-memory key-value store in C++23.

## Build
Requires CMake 3.20+ and a C++23 compiler.

```sh
cmake -B build
cmake --build build
./build/redis_clone
```

## Usage
- `SET key value`
- `GET key`
- `DEL key [key ...]`

Commands are case-insensitive. Keys and values are not.

```
> SET hello world
OK
> GET bye
(nil)
> GET hello
world
> SET one two
OK
> DEL bye
0
> DEL hello one
2
> GET hello
(nil)
```

## Roadmap
- [x] Command loop with GET, SET and DEL
- [x] Split commands into functions
- [ ] TCP server
- [ ] Handle many clients at once
- [ ] Save data to disk
- [ ] Tests and benchmarks

## Known limits
- Single-threaded
- No saving to disk
- Values cannot contain spaces

Design notes: see [NOTES.md](NOTES.md).