// SF2565/FSF3565 Assignment 2 skeleton code (author: Bjorn Wehlin)

#include "image_skeleton.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <cstring>

// cleanup function, used to free allocated resources
void Image::cleanup() {
    delete[] data;  //delete the data 
    data = nullptr; //avoid reference errors
}

//"rule of 5 functions", defined here to avoid importing stb in header
Image::~Image() {
    if (data) {
      cleanup(); //cleanup helper function
  }
}

Image::Image(const Image& other) {
    m = other.m;
    n = other.n;
    k = other.k;

    if (other.data) {
        data = new Pixel[m * n]; //initializing empty Pixel array
        std::copy(other.data, other.data + m * n, data);
    }
}

//deep copy overloading of "=", allows for copying Images without pointer issues
Image& Image::operator=(const Image& other) {
    if (this != &other) {
        cleanup(); 
    }
    m = other.m;
    n = other.n;
    k = other.k;

    //check if other has any data loaded
    if (other.data) {
        data = new Pixel[m * n];
        std::copy(other.data, other.data + m * n, data);
    }

    return *this;
}

//copy operator, steals the pointer from other
Image::Image(Image&& other) {
    //steal everything from other
    m = other.m;
    n = other.n;
    k = other.k;
    data = other.data;

    //other is emptied but still valid to destruct
    other.m = 0; 
    other.n = 0;
    other.k = 0;

    other.data = nullptr; //other no longer owns the memory
}

//move assignment
Image& Image::operator=(Image&& other) {
    if (this != &other) {
        cleanup(); //clean any memory of this Image

        //steal everything from other
        m = other.m;
        n = other.n;
        k = other.k;
        data = other.data;

        //emptying other
        other.m = 0; 
        other.n = 0;
        other.k = 0;
        other.data = nullptr; //other no longer owns the memory
    }

    return *this;
}

Image loadImageFromFile(const std::string& filename)
{
    Image image; //initialize Image object

    //get information about image (mainly dimensions, we assume a JPG with RGB = 3 channels)
    int ok;
    ok = stbi_info(filename.c_str(), &image.m, &image.n, &image.k);
    if (!ok) {
        
    }

    //loads the data using the extracted dimensions
    image.data = stbi_load(filename.c_str(), &image.m, &image.n, &image.k, 3);

    return image;
}



void saveImageAsJpeg(const Image& image, const std::string& filename)
{
    int comp = 100; 
    int quality = 100; //100% quality, no compression
    int ok = stbi_write_jpg(filename.c_str(), image.m, image.n, image.k, image.data, quality);
    return;
}


