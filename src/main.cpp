#include <fstream>
#include "core/canvas.h" 

int main() {
    // std::ofstream out("out.ppm");
    // out << "P3\n256 256\n255\n";
    // for (int y = 0; y < 256; ++y)
    //     for (int x = 0; x < 256; ++x)
    //         out << x << ' ' << y << " 128\n";

    Canvas canvas(299, 299);
    for (int y = 0; y < 299; y++) {
        for (int x = 0; x < 299; x++) {
            canvas.putPixel(x, y, {0, 0, 0});
        }
    }
    canvas.save("out.ppm");
}