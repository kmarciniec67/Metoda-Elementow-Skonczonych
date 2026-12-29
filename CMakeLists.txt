cmake_minimum_required(VERSION 3.24)
project(Metoda_Elementow_Skonczonych)

set(CMAKE_CXX_STANDARD 17)

# 1. Pobieranie biblioteki nlohmann/json
include(FetchContent)
FetchContent_Declare(
        json
        URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(json)

# 2. Twój plik wykonywalny
add_executable(Metoda_Elementow_Skonczonych main.cpp)

# 3. Podpięcie biblioteki do projektu
target_link_libraries(Metoda_Elementow_Skonczonych PRIVATE nlohmann_json::nlohmann_json)