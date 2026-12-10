#include <fstream>
#include <vector>
#include <algorithm> 
#include <cmath>

struct Color {

    int r;
    int g;
    int b;

    Color(int r, int g, int b) {
        // clamp channels below 0 or above 255 
        this->r = std::clamp(r, 0, 255);
        this->g = std::clamp(g, 0, 255);
        this->b = std::clamp(b, 0, 255);
    }

    Color operator+(Color other) {
        return Color(std::clamp(this->r + other.r, 0, 255),
                    std::clamp(this->g + other.g, 0, 255),
                    std::clamp(this->b + other.b, 0, 255));
    }

    Color operator-(Color other) {
        return Color(std::clamp(this->r - other.r, 0, 255),
                    std::clamp(this->g - other.g, 0, 255),
                    std::clamp(this->b - other.b, 0, 255));        
    }

    // multiplies channels pairwise
    Color operator*(Color other) {
        return Color(std::clamp(this->r * other.r, 0, 255),
                    std::clamp(this->g * other.g, 0, 255),
                    std::clamp(this->b * other.b, 0, 255));
    }

    // multiply all 3 channels by the same scalar factor
    void scale(float factor) {
        auto scaleChannel = [factor](int channel) {
            float scaled = std::round(factor * channel);
            return static_cast<int>(std::clamp(scaled, 0.0f, 255.0f));
        };

        this->r = scaleChannel(this->r);
        this->g = scaleChannel(this->g);
        this->b = scaleChannel(this->b);
    }
};

struct Canvas {
    
    int w;
    int h;
    std::vector<Color> pixels;

    Canvas(int w, int h) {
        this->w = w;
        this->h = h;
        int numPixels = w * h;
        Color white(255, 255, 255);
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