#pragma once
#include <cstdint>
#include <vector>
#include <string_view>
#include <optional>
#include "font.hpp"

struct Color
{
    Color(){};
    Color(uint8_t r,uint8_t g,uint8_t b)
    {
        R = r;
        G = g;
        B = b;
    };
    uint8_t R = 0;
    uint8_t G = 0;
    uint8_t B = 0;
};

class OCImage
{
public:
    struct Char
    {
        int32_t Code;
        uint8_t BGColor;
        uint8_t FGColor;
    };

    uint16_t Width;
    uint16_t Height;
    std::vector<Char> Data;
};

class TextImage
{
public:
    struct Char
    {
        int32_t Code;
        Color BGColor;
        Color FGColor;
    };

    uint16_t Width;
    uint16_t Height;
    std::vector<Char> Data;
};

class Converter
{
public:
    std::optional<TextImage> Convert(std::string_view pathToImage, const Font& font, uint16_t widthChar, uint16_t heighthar);
    bool SaveToFile(std::string_view path, const TextImage& image, const Font& font);
};