#include "font.hpp"
#include <iostream>
#include <fstream>
#include <string>
#include <charconv>
#include <stb/stb_image.h>
#include <stb/stb_image_write.h>

bool Font::Load(std::string_view path)
{
    try
    {    
        std::ifstream fontFile(path.data());
        if(!fontFile.is_open())
            return false;

        std::string glyphString;
        while(std::getline(fontFile,glyphString))
        {
            auto delimiterPos = glyphString.find_first_of(':');

            std::string_view glyphCodeStr(glyphString.begin(), glyphString.begin() + delimiterPos);
            int32_t glyphCode;
            {
                auto [ptr, ec] = std::from_chars(glyphCodeStr.data(), glyphCodeStr.data() + glyphCodeStr.size(), glyphCode, 16);
                if(ec != std::errc() || ptr != glyphCodeStr.data() + glyphCodeStr.size())
                    return false;
            }

            std::string_view glyphDataStr(glyphString.begin() + delimiterPos + 1, glyphString.end());
            auto glyphDataSize = glyphDataStr.size();
            if( glyphDataSize != 32 && glyphDataSize != 64)
                return false;
            
            size_t glyphRows = 16;
            size_t glyphCols = glyphDataSize / 4;
            size_t glyphRowSizeCh = glyphCols / 4;
            std::vector<int8_t> glyphData(glyphRows*glyphCols, 0);
            size_t bgCount = 0;
            size_t fgCount = 0;
            for(size_t row = 0; row < glyphRows; ++row)
            {
                uint32_t glyphRowData;
                {
                    auto rowDataBegin = glyphDataStr.data() + row * glyphRowSizeCh;
                    auto rowDataEnd = glyphDataStr.data() + row * glyphRowSizeCh + glyphRowSizeCh;
                    auto [ptr, ec] = std::from_chars(rowDataBegin, rowDataEnd, glyphRowData, 16);
                    if(ec != std::errc() || ptr != rowDataEnd)
                        return false;
                }
                for(size_t col = glyphCols; col > 0; --col)
                {
                    glyphData[row*glyphCols + col-1] = glyphRowData & 1;
                    if (glyphRowData & 1)
                        fgCount++;
                    else
                        bgCount++;
                    glyphRowData >>= 1;
                }
            }
            Glyph glyph;
            glyph.Code = glyphCode;
            glyph.Height = static_cast<std::uint32_t>(glyphRows);
            glyph.Width = static_cast<std::uint32_t>(glyphCols);
            glyph.FGCount = fgCount;
            glyph.BGCount = bgCount;
            glyph.Data = std::move(glyphData);

            if(glyph.Width == 8)
            {
                Glyphs.push_back(glyph);
                GlyphsIndex[glyph.Code] = Glyphs.size() - 1;
            }
        }

    }
    catch(const std::exception& e)
    {
        return false;
    }

    return true;
}

bool Font::SaveImage(std::string_view path)
{
    int glyphsPerRow = 16;
    int imageWidth = (glyphsPerRow) * 16;
    int imageHeight = (int)((Glyphs.size() / glyphsPerRow + 1) * 16);
    if(imageHeight == 0 || imageWidth == 0)
        return false;

    int imageChannels = 3;
    int imageStride = imageChannels*imageWidth;
    std::vector<uint8_t> imgData(imageHeight*imageStride, 0);

    auto drawGlyph = [&](const Glyph& glyph, int xPos, int yPos)
    {
        for(int x = 0; x < glyph.Width; ++x)
        {
            for( int y = 0; y < glyph.Height; ++y)
            {
                int curPixelOffset = (yPos+y) * imageStride + (xPos+x) * imageChannels;
                if(glyph.Data[y*glyph.Width + x] == 1)
                {
                    imgData[curPixelOffset] = 255;   //R
                    imgData[curPixelOffset+1] = 255; //G
                    imgData[curPixelOffset+2] = 255; //B
                }
            }
        }
    };

    for(int glyphIndex = 0; glyphIndex < Glyphs.size(); ++glyphIndex)
    {
        int curX = (glyphIndex % glyphsPerRow) * 16;
        int curY = (glyphIndex / glyphsPerRow) * 16;
        const auto& currentGlyph = Glyphs[glyphIndex];
        drawGlyph(currentGlyph, curX,curY);
    }

    if(0 == stbi_write_png(path.data(), imageWidth, imageHeight, imageChannels,imgData.data(), imageStride ))
        return false;

    return true;
}

const Glyph &Font::GetGlyph(int32_t code) const
{
    auto it = GlyphsIndex.find(code);
    if(it != GlyphsIndex.end())
        return Glyphs[it->second];

    return Glyphs[0];
}
