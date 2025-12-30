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
  Pixel* data; //allocates space on the heap for the pixel data through a pointer
  
  //default constructor
  Image() {
    m = 0;
    n = 0;
    k = 0;
    data = nullptr;
  }

  ~Image(); //destructor
  Image(const Image& other); //copy constructor
  Image& operator=(const Image& other); //copy assignment
  Image(Image&& other); //move constructor
  Image& operator=(Image&& other); //move assignment

  Pixel& operator()(size_t x, size_t y)
  {
    
  }

  const Pixel& operator()(size_t x, size_t y) const
  {
    
  }

private:
    void cleanup(); //helper function to remove data
};

Image loadImageFromFile(const std::string& filename);
void saveImageAsJpeg(const Image& image, const std::string& filename);

#endif // IMAGE_SKELETON_HPP
