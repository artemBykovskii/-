#include <fstream>
#include <iostream>
#include <cstdio>

static bool load_file_bytes(const char* path, unsigned char* headers,
                            const int size, const int pos = 0) {
    std::ifstream file(path, std::ios::binary);

    if (!file) {
        return false;
    }

    file.seekg(pos, std::ios::beg);
    file.read(reinterpret_cast<char*>(headers), size);

    return file.gcount() == size;
}

int main(const int argc, char** argv) {
    const char* path = argc > 1 ? argv[1] : "../lena.bmp";

    unsigned char buffer[54] {};

    if (!load_file_bytes(path, buffer, 54)) {
        printf("Failed to load file: %s\n", path);
        return 1;
    }

    if (buffer[0] != 'B' || buffer[1] != 'M') {
        printf("File is not a BMP image: %s\n", path);
        return 1;
    }

    int* file_size = (int*)(buffer + 2);
    int* reserved = (int*)(buffer + 6);
    int* dataoffset = (int*)(buffer + 10);
    int* size = (int*)(buffer + 14);
    int* width = (int*)(buffer + 18);
    int* height = (int*)(buffer + 22);

    short* planes = (short*)(buffer + 26);
    short* bitcount = (short*)(buffer + 28);

    int* compression = (int*)(buffer + 30);
    int* imagesize = (int*)(buffer + 34);
    int* xpixelsperm = (int*)(buffer + 38);
    int* ypixelsperm = (int*)(buffer + 42);
    int* colorsused = (int*)(buffer + 46);
    int* colorsimportant = (int*)(buffer + 50);

    std::cout << *file_size       << ' '
              << *reserved        << ' '
              << *dataoffset      << ' '
              << *size            << ' '
              << *width           << ' '
              << *height          << ' '
              << *planes          << ' '
              << *bitcount        << ' '
              << *compression     << ' '
              << *imagesize       << ' '
              << *xpixelsperm     << ' '
              << *ypixelsperm     << ' '
              << *colorsused      << ' '
              << *colorsimportant << std::endl;

    const int w = *width;
    const int h = (*height < 0) ? -*height : *height;

    if (w <= 0 || h <= 0 || *bitcount != 24 || *compression != 0) {
        printf("Unsupported BMP format\n");
        return 1;
    }

    const int row_size = w * 3;
    const int data_size = row_size * h;

    unsigned char* pixels = new unsigned char[data_size];

    if (!load_file_bytes(path, pixels, data_size, *dataoffset)) {
        printf("Failed to read pixel data\n");
        delete[] pixels;
        return 1;
    }

    int* top_row = new int((*height > 0) ? h - 1 : 0);
    int* bottom_row = new int((*height > 0) ? 0 : h - 1);

    unsigned char* bottom_left = pixels + *bottom_row * row_size;
    unsigned char* bottom_right = bottom_left + (w - 1) * 3;

    unsigned char* upper_left = pixels + *top_row * row_size;
    unsigned char* upper_right = upper_left + (w - 1) * 3;

    printf("Top-left     R:%d G:%d B:%d\n",
           upper_left[2], upper_left[1], upper_left[0]);

    printf("Top-right    R:%d G:%d B:%d\n",
           upper_right[2], upper_right[1], upper_right[0]);

    printf("Bottom-left  R:%d G:%d B:%d\n",
           bottom_left[2], bottom_left[1], bottom_left[0]);

    printf("Bottom-right R:%d G:%d B:%d\n",
           bottom_right[2], bottom_right[1], bottom_right[0]);

    delete[] top_row;
    delete[] bottom_row;
    delete[] pixels;

    return 0;
}
