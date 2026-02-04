configure:
    cmake -S . -B build

build:
    cmake --build build

run FILE: build
    ./build/sena-pool {{FILE}}

clean:
    rm -rf build/

format:
    clang-format -i src/*.cpp