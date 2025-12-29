// SF2565/FSF3565 Assignment 2 skeleton code (author: Bjorn Wehlin)

#include "image_skeleton.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

Image loadImageFromFile(const std::string& filename)
{
    Image image; //initialize Image object

    //get information about image (mainly dimensions, we assume a JPG with RGB = 3 channels)
    int ok;
    ok = stbi_info(filename.c_str(), &image.m, &image.n, &image.k);

    //loads the data using the extracted dimensions
    image.data = stbi_load(filename.c_str(), &image.m, &image.n, &image.k, 3);

    return image;
}

//defined here to avoid importing stb in header
Image::~Image() {
    if (data) {
      stbi_image_free(data);
  }
}

void saveImageAsJpeg(const Image& image, const std::string& filename)
{
    int comp = 100; 
    int quality = 100; //100% quality, no compression
    int ok = stbi_write_jpg(filename.c_str(), image.m, image.n, image.k, image.data, quality);
    return;
}


