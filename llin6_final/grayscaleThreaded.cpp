#include <iostream>
#include <vector>
#include <thread>
#include <png.h>

void grayscaleThreaded(png_bytep* image, int width, int height, int channels, int numThreads) {
    auto worker = [&](int startRow, int endRow) {
        for (int y = startRow; y < endRow; ++y) {
            png_bytep row = image[y];
            for (int x = 0; x < width; ++x) {
                png_bytep px = &row[x * channels];
                png_byte gray = static_cast<png_byte>(0.3 * px[0]
                                                   + 0.59 * px[1]
                                                   + 0.11 * px[2]);
                px[0] = px[1] = px[2] = gray;
            }
        }
    };

    std::vector<std::thread> threads;
    int baseRows = height / numThreads;
    int extra    = height % numThreads;
    int current  = 0;
    for (int i = 0; i < numThreads; ++i) {
        int rows = baseRows + (i < extra ? 1 : 0);
        threads.emplace_back(worker, current, current + rows);
        current += rows;
    }

    for (auto& t : threads)
        if (t.joinable()) t.join();
}
