#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstring>
#include <iostream>
#include <vector>

#include <cmath>
#include <cstdlib>
#include <ctime>
#include "aux/ppm.hpp"
#include <fstream> 
#include <sstream>

color white = {255, 255, 255}; 
color red = {255, 0, 0}; 
color green = {0,255, 0}; 
color blue = {  0, 0, 255};

void line(int ax, int ay, int bx, int by, ppm &framebuffer, color color) {
    bool steep = std::abs(ax-bx) < std::abs(ay-by);
    if (steep) { // if the line is steep, we transpose the image
        std::swap(ax, ay);
        std::swap(bx, by);
    }
    if (ax>bx) { // make it left−to−right
        std::swap(ax, bx);
        std::swap(ay, by);
    }
    float c = (by - ay) / static_cast<float>(bx - ax); 
    double dy = ay; 

    for (int x=ax; x<=bx; x++) {
        int y = std::round( dy );
        if (steep) // if transposed, de−transpose
            framebuffer.set(y, x, color);
        else
            framebuffer.set(x, y, color);
        dy += c; 
    }
}

int main(int argc, char** argv) {
    constexpr int width  = 2048; 
    constexpr int height = 2048; 
    ppm framebuffer(width, height);

    std::vector<int> X, Y; 

    float mx_x = -1e30, mn_x = 1e30, mx_y = -1e30, mn_y = 1e30; 


    std::ifstream fin("diablo3_pose.obj"); 
    std::string cur_line; 

    while (std::getline(fin, cur_line)) {
        std::stringstream ss(cur_line); 

        std::string id; ss >> id;
        if (id == "v") {
            float x, y, z; 
            ss >> x >> y >> z; 
            x = (x + 1)/2; 
            y = (y + 1)/2;
            mn_x = std::min(mn_x, x); 
            mx_x = std::max(mx_x, x); 
            mn_y = std::min(mn_y, y); 
            mx_y = std::max(mx_y, y); 



            X.emplace_back(std::min(width - 1, (int)round(x*width)));
            Y.emplace_back(std::min(height - 1, (int)round(y*height))); 
        }
        else if (id == "f") {
            int i, j, k; 
            ss >> i; 
            char _; 
            int __; 
            ss >> _ >> __ >> _ >> __; 
            
            ss >> j; 
            ss >> _ >> __ >> _ >> __; 

            ss >> k; 
            ss >> _ >> __ >> _ >> __; 

            i--; j--; k--; 
            line(X[i], Y[i], X[j], Y[j], framebuffer, red); 
            line(X[j], Y[j], X[k], Y[k], framebuffer, red); 
            line(X[k], Y[k], X[i], Y[i], framebuffer, red); 
        }
    }

    framebuffer.writefile("framebuffer.ppm"); 
    return 0; 
}
