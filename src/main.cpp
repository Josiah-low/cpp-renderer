#include <fstream>

int main() {
    std::ofstream out("out.ppm");
    out << "P3\n256 256\n255\n";
    for (int y = 0; y < 256; ++y)
        for (int x = 0; x < 256; ++x)
            out << x / 2 << ' ' << y / 2 << " 128\n";
}