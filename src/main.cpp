#include <fstream>
#include "core/canvas.h" 

int main() {
    // std::ofstream out("out.ppm");
    // out << "P3\n256 256\n255\n";
    // for (int y = 0; y < 256; ++y)
    //     for (int x = 0; x < 256; ++x)
    //         out << x << ' ' << y << " 128\n";

    Canvas canvas(2, 2);
    canvas.putPixel(-1, 0, {255, 0, 0});
    canvas.putPixel(-1, -1, {0, 255, 0});
    canvas.putPixel(0, -1, {0, 0, 255}); 
    canvas.save("out.ppm");
}