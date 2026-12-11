#include <cstdio>
#include <cstdlib>
void writePPMImage(int* data, int width, int height,
                   const char* filename, int maxIterations) {
    FILE* fp = std::fopen(filename, "wb");
    if (!fp) { std::fprintf(stderr, "Error opening %s\n", filename); return; }
    std::fprintf(fp, "P6\n%d %d\n%d\n", width, height, 255);
    for (int i = 0; i < width * height; ++i) {
        unsigned char v = (unsigned char)((data[i] * 255) / maxIterations);
        std::fwrite(&v, 1, 1, fp);
        std::fwrite(&v, 1, 1, fp);
        std::fwrite(&v, 1, 1, fp);
    }
    std::fclose(fp);
}
