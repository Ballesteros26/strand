mkdir -p build
cmake -B build -G Xcode -DCMAKE_BUILD_TYPE=Release
cmake --build ./build --config Release
