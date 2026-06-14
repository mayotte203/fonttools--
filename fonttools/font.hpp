#pragma once
#include <string_view>
#include <vector>
#include <unordered_map>

class Glyph
{
public:
    int32_t Code;
    uint8_t Width;
    uint8_t Height;
    size_t BGCount = 0;
    size_t FGCount = 0;
    std::vector<int8_t> Data;
};

class Font
{
public:
    bool Load(std::string_view path);
    bool SaveImage(std::string_view path);
    const Glyph& GetGlyph(int32_t code) const;

    std::vector<Glyph> Glyphs;
    std::unordered_map<int32_t, size_t> GlyphsIndex;
};