#include <fstream> 
#include <vector>
#include <string>
#include "color.hpp"

struct ppm {
    int width, height; 
    std::vector<std::vector<color>> buffer; 
    ppm(int height, int width) : width(width), height(height) {
        buffer.assign(height, std::vector<color>(width)); 
    }

    void set(int x, int y, color c) {
        buffer[y][x] = c; 
    }

    void writefile(std::string filename) {
        std::ofstream fout(filename); 
        fout << "P6" << '\n'; 
        fout << width << ' ' << height << '\n'; 
        fout << 255 << '\n'; 

        for (int i = height - 1; i >= 0; i--) {
            for (int j = 0; j < width; j++) {
                for (int k = 0; k < 3; k++) {
                    fout << buffer[i][j].rgb[k]; 
                }
            }
        }
    }
}; 

