// SF2565/FSF3565 Assignment 2 skeleton code (author: Bjorn Wehlin)

#ifndef IMAGE_SKELETON_HPP
#define IMAGE_SKELETON_HPP

#include <string>
#include <stdexcept>
#include <cstddef>

struct Pixel
{
  double r, g, b;
};

class Image
{
public:
  size_t m, n, k; //m, n are dimensions of the image, k is the number of channels OBS: IN THE IMAGE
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

  //accesses the Pixel at (x, y), can modify
  Pixel& operator()(size_t x, size_t y)
  {
    if (x >= m || y >= n) {
      throw std::out_of_range("Pixel coordinates exceed the image bounds!");
    }
    return data[y * m + x];
  }

  //accesses the Pixel at (x, y), read only (const)
  const Pixel& operator()(size_t x, size_t y) const
  {
    if (x >= m || y >= n) {
      throw std::out_of_range("Pixel coordinates exceed the image bounds!");
    }
    return data[y * m + x];
  }

private:
    void cleanup(); //helper function to remove data
};

Image loadImageFromFile(const std::string& filename);
void saveImageAsJpeg(const Image& image, const std::string& filename);
Image gammaCorrection(Image& image, const double gamma);

//exception classes to help with error handling
//loading exception
class ImageLoadException : public std::runtime_error {
public:
  explicit ImageLoadException(const std::string& msg) : std::runtime_error("Image load error: " + msg) {}
};

//saving exception
class ImageSaveException : public std::runtime_error {
public:
  explicit ImageSaveException(const std::string& msg) : std::runtime_error("Image load error: " + msg) {}
};

class GammaException : public std::runtime_error {
public:
  explicit GammaException(const std::string& msg) : std::runtime_error("Gamma correction error: " + msg) {}
};

#endif // IMAGE_SKELETON_HPP