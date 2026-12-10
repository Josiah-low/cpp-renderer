#include <fstream>
#include <vector>

struct Color {
    int r;
    int g;
    int b;
};

Color white = {255, 255, 255};

struct Canvas {
    int w;
    int h;
    std::vector<Color> pixels;

    Canvas(int w, int h) {
        this->w = w;
        this->h = h;
        int numPixels = w * h;
        for (int i = 0; i < numPixels; i++) {
            pixels.push_back(white);
        }
    }

    void putPixel(int x, int y, Color color) {
        int col = (w / 2) + x;
        int row = (h / 2) - 1 - y;
        // pixel off screen
        bool outOfRange = (col < 0) || (col >= w) || (row < 0) || (row >= h);
        // only place pixel if it's not off screen
        if (!outOfRange) {
            pixels.at(row * w + col) = color;
        }  
    }

    void save(const char* path) const {
        std::ofstream out(path);
        out << "P3\n" << w << ' ' << h << "\n255\n";
        for (Color p : pixels) {
            out <<  p.r << ' ' << p.g << ' ' << p.b << '\n';
        }
    }
};