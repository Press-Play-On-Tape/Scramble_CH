#pragma once

class Rect {

    public:

        int32_t x;      
        int16_t y;      
        uint8_t width;  
        uint8_t height; 

        Rect() = default;

        constexpr Rect(int32_t x, int32_t y, uint8_t width, uint8_t height)      // x was 16 bits on the Pokitto
            : x(x), y((int16_t)y), width(width), height(height)
        {   }

 };