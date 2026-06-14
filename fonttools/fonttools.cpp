#include "font.hpp" 
#include "converter.hpp"

int main(int argc, char* argv[])
{
  Font font;
  font.Load("D:\\Work\\Projects\\opencomputersstuff\\fonttools++\\fonttools\\font.hex");
  font.SaveImage("D:\\Work\\Projects\\opencomputersstuff\\fonttools++\\fonttools\\font.png");
  
  Converter converter;
  auto convImage = converter.Convert("D:\\Work\\Projects\\opencomputersstuff\\fonttools++\\fonttools\\5.png", font, 159, 50);
  if(convImage.has_value())
    converter.SaveToFile("D:\\Work\\Projects\\opencomputersstuff\\fonttools++\\fonttools\\5_conv.png", convImage.value(), font);

  return 0;
}