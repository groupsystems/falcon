<p align="center">
  <img src="assets/http-server-header.svg" alt="Pixel-art HTTP server banner" width="100%">
</p>

# C++ HTTP Server

 Portfolio HTTP server written in C++ with `cpp-httplib` and `nlohmann/json`.

## Features

- GET and POST routing
- JSON API responses
- `/health`, `/about`, `/projects`, and `/contact` endpoints
- Request validation and HTTP error handling

## Build

### CMake

```powershell
cmake -S . -B build-ninja -G Ninja -DCMAKE_CXX_COMPILER=g++
cmake --build build-ninja
```

### Direct g++

```powershell
g++ -std=c++17 -Wall -Wextra -Iinclude src\main.cpp src\router.cpp -lws2_32 -o httpserver.exe
```

## Run

```powershell
.\httpserver.exe
```

The server listens on `localhost:8080`.

## Dependencies

- [cpp-httplib](https://github.com/yhirose/cpp-httplib)
- [nlohmann/json](https://github.com/nlohmann/json)

