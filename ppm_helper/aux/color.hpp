#include <array>

struct color {
    std::array<uint8_t, 3> rgb{}; 
    color() = default; 
    color(uint8_t r, uint8_t g, uint8_t b) : rgb{r, g, b} {} 
}; 

