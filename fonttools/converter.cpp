#include "converter.hpp"
#include <stb/stb_image.h>
#include <stb/stb_image_write.h>
#include <stb/stb_image_resize2.h>
#include <limits>
#include <iostream>
#include <array>

namespace
{
    uint64_t ColorDistance(const Color& a, const Color& b)
    {
        uint64_t aR = a.R;
        uint64_t aG = a.G;
        uint64_t aB = a.B;
        uint64_t bR = b.R;
        uint64_t bG = b.G;
        uint64_t bB = b.B;
        return (aR - bR)*(aR - bR) + (aG - bG)*(aG - bG) + (aB - bB)*(aB - bB);
    }
};

std::optional<TextImage> Converter::Convert(std::string_view pathToImage, const Font &font, uint16_t widthChar, uint16_t heightChar)
{
    int imageWidth;
    int imageHeight;
    int imageChannels;
    int desiredChannels = 3;
    unsigned char* inputImageData = stbi_load(pathToImage.data(),&imageWidth,&imageHeight,&imageChannels,desiredChannels);
    if(inputImageData == nullptr)
        return std::nullopt;

    // calc new image size
    float imageAspectRatio = (float)imageWidth/(float)imageHeight;
    int desiredImageWidth = widthChar * 8;
    int desiredImageHeight = heightChar * 16;
    float desiredAspectRatio = (float)desiredImageWidth/(float)desiredImageHeight;
    int resizeImageWidth;
    int resizeImageHeight;
    if(imageAspectRatio > desiredAspectRatio)
    {
        resizeImageWidth = desiredImageWidth;
        resizeImageHeight = (int)(resizeImageWidth / imageAspectRatio);
    }
    else
    {
        resizeImageHeight = desiredImageHeight;
        resizeImageWidth = (int)(resizeImageHeight * imageAspectRatio);
    }
    int imageStride = imageWidth*desiredChannels;
    int resizeImageStride = resizeImageWidth*desiredChannels;
    unsigned char* resizedImageData = stbir_resize_uint8_srgb(inputImageData, imageWidth,imageHeight,imageStride,nullptr,resizeImageWidth,resizeImageHeight,resizeImageStride,STBIR_RGB);

    stbi_image_free(inputImageData);

    if(resizedImageData == nullptr)
        return std::nullopt;

    // pad image
    int padLeft = (desiredImageWidth - resizeImageWidth) / 2;
    int padTop = (desiredImageHeight - resizeImageHeight) / 2;
    Color padColor{0,0,0};

    auto getImageChunk = [&](int xChar, int yChar) -> std::array<Color, 128>
    {
        std::array<Color, 128> imageChunk{padColor};
        for (int y = 0; y < 16; ++y)
        {
            for (int x = 0; x < 8; ++x)
            {
                int xPixel = xChar * 8 + x - padLeft;
                int yPixel = yChar * 16 + y - padTop;
                if(xPixel >= 0 && xPixel < resizeImageWidth
                && yPixel >= 0 && yPixel < resizeImageHeight)
                {
                    int pixelDataOffset = yPixel*resizeImageStride + xPixel*desiredChannels;
                    imageChunk[8*y + x].R = resizedImageData[pixelDataOffset];
                    imageChunk[8*y + x].G = resizedImageData[pixelDataOffset+1];
                    imageChunk[8*y + x].B = resizedImageData[pixelDataOffset+2];
                }
            }
        }
        return imageChunk;
    };

    struct CompareResult
    {
        uint64_t error = 0;
        Color BGColor;
        Color FGColor;
    };

    auto compareGlyphToChunk = [&](const Glyph& glyph, const std::array<Color, 128>& imageChunk, uint64_t minError) -> CompareResult
    {
        CompareResult result;
        // Find average color per plane
        int fgAccR = 0;
        int fgAccG = 0;
        int fgAccB = 0;
        int bgAccR = 0;
        int bgAccG = 0;
        int bgAccB = 0;
        for(int y = 0; y < 16; ++y)
        {
            for(int x = 0; x < 8; ++x)
            {
                int pixelOffset = y*8+x;
                const Color& color = imageChunk[pixelOffset];
                if(glyph.Data[pixelOffset] == 1)
                {
                    fgAccR += color.R;
                    fgAccG += color.G;
                    fgAccB += color.B;
                }
                else
                {
                    bgAccR += color.R;
                    bgAccG += color.G;
                    bgAccB += color.B;
                }
            }
        }
        size_t fgCount = glyph.FGCount ? glyph.FGCount : 1; 
        size_t bgCount = glyph.BGCount ? glyph.BGCount : 1; 
        Color fgColor((uint8_t)(fgAccR/fgCount),(uint8_t)(fgAccG/fgCount),(uint8_t)(fgAccB/fgCount));
        Color bgColor((uint8_t)(bgAccR/bgCount),(uint8_t)(bgAccG/bgCount),(uint8_t)(bgAccB/bgCount));
        result.FGColor = fgColor;
        result.BGColor = bgColor;

        // Find error
        for(int y = 0; y < 16; ++y)
        {
            for(int x = 0; x < 8; ++x)
            {
                int pixelOffset = y*8+x;
                const Color& color = imageChunk[pixelOffset];
                if(glyph.Data[pixelOffset] == 1)
                {
                    result.error += ColorDistance(fgColor, color);
                }
                else
                {
                    result.error += ColorDistance(bgColor, color);
                }
                if(result.error > minError)
                    return result;
            }
        }

        return result;
    };

    std::vector<TextImage::Char> resultImageData(widthChar*heightChar);
    for(int yChar = 0; yChar < heightChar; ++yChar)
    {
        for(int xChar = 0; xChar < widthChar; ++xChar)
        {
            uint64_t minError = std::numeric_limits<uint64_t>::max();
            auto imageChunk = getImageChunk(xChar,yChar);
            auto& curChar = resultImageData[yChar*widthChar+xChar];
            for(const auto& glyph : font.Glyphs)
            {
                auto compareResult = compareGlyphToChunk(glyph, imageChunk,minError);
                if(compareResult.error < minError)
                {
                    minError = compareResult.error;
                    curChar.Code = glyph.Code;
                    curChar.BGColor = compareResult.BGColor;
                    curChar.FGColor = compareResult.FGColor;
                }
            }
        }
        std::cout << "Finished: " << yChar << std::endl;
    }

    stbi_image_free(resizedImageData);

    TextImage resultImage;
    resultImage.Width = widthChar;
    resultImage.Height = heightChar;
    resultImage.Data = std::move(resultImageData);
    return resultImage;
}

bool Converter::SaveToFile(std::string_view path, const TextImage &image, const Font& font)
{
    int channels = 3;
    int pixelWidth = image.Width * 8;
    int pixelHeight = image.Height * 16;
    int pixelStride = pixelWidth * channels;
    std::vector<uint8_t> pixelData(pixelStride* pixelHeight,0);
    for(int yChar = 0; yChar < image.Height; ++yChar)
    {
        for(int xChar = 0; xChar < image.Width; ++xChar)
        {
            int charOffset = yChar * image.Width + xChar;
            const TextImage::Char& curChar = image.Data[charOffset];
            const Glyph& glyph = font.GetGlyph(curChar.Code);
            for(int y = 0; y < 16; ++y)
            {
                for(int x = 0; x < 8; ++x)
                {
                    int imagePixelOffset = (yChar * 16 + y) * pixelStride + (xChar * 8 + x) * channels;
                    int glyphPixelOffset = y * 8 + x;
                    if(glyph.Data[glyphPixelOffset] == 1)
                    {
                        pixelData[imagePixelOffset] = curChar.FGColor.R;
                        pixelData[imagePixelOffset+1] = curChar.FGColor.G;
                        pixelData[imagePixelOffset+2] = curChar.FGColor.B;
                    }
                    else
                    {
                        pixelData[imagePixelOffset] = curChar.BGColor.R;
                        pixelData[imagePixelOffset+1] = curChar.BGColor.G;
                        pixelData[imagePixelOffset+2] = curChar.BGColor.B;
                    }
                }
            }
        }
    }
    if(0 == stbi_write_png(path.data(), pixelWidth, pixelHeight, channels,pixelData.data(), pixelStride ))
        return false;

    return true;
}
