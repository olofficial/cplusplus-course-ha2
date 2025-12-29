// SF2565/FSF3565 Assignment 2 skeleton code (author: Bjorn Wehlin)

#ifndef IMAGE_SKELETON_HPP
#define IMAGE_SKELETON_HPP

#include <string>

struct Pixel
{
  double r, g, b;
};

class Image
{
public:
  int m, n, k; //m, n are dimensions of the image, k is the number of channels (in our case k := 3)
  unsigned char* data; //allocates space on the heap for the pixel data through a pointer
  /*Pixel& operator()(size_t x, size_t y)
  {
    
  }

  const Pixel& operator()(size_t x, size_t y) const
  {
    
  }*/

  ~Image(); //destructor

private:
  
};

Image loadImageFromFile(const std::string& filename);
void saveImageAsJpeg(const Image& image, const std::string& filename);

#endif // IMAGE_SKELETON_HPP
