// SF2565/FSF3565 Assignment 2 skeleton code (author: Bjorn Wehlin)

#include "image_skeleton.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <cstring>
#include <string> //for checking file types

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
        std::copy(other.data, other.data + m * n * k, data);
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
        std::copy(other.data, other.data + m * n * k, data);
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

Image loadImageFromFile(const std::string& filename) {
    if (filename.size() >= 4) {
        //extract file ending (in the case of .jpg, nonconformant formats (like .toml) throw errors)
        std::string ext = filename.substr(filename.size() - 4);
        if (ext != ".jpg") {
            throw ImageLoadException("Invalid filename, either file extension not included or file not jpg!");
        }
    }

    Image image; //initialize Image object

    //we use stbi_t for type safety but stbi_info uses int*, so we define temporary ints
    int width, height, channels;

    //get information about image (mainly dimensions, we assume a JPG with RGB = 3 channels)
    int ok;
    ok = stbi_info(filename.c_str(), &width, &height, &channels);
    if (!ok) {
        throw ImageLoadException("Can't read info in " + filename);
    }

    //convert to size_t
    image.m = static_cast<size_t>(width);
    image.n = static_cast<size_t>(height);
    image.k = static_cast<size_t>(channels);

    //check dimensions (m, n) and channels (k) 
    if (image.m <= 0 || image.n <= 0 || image.k <= 0) {
        throw ImageLoadException("Invalid dimensions in " + filename);
    }

    //if filename is a valid image, loads the data using the extracted dimensions into a temporary unsigned char pointer
    //stbi_load also expects int*
    unsigned char* tmp = stbi_load(filename.c_str(), &width, &height, &channels, 3);

    if (!tmp) {
        throw ImageLoadException("Failed to load image!");
    }

    //updating image with the actually loaded dimensions in case stbi_info lied :-)
    image.m = static_cast<size_t>(width);
    image.n = static_cast<size_t>(height);
    image.k = static_cast<size_t>(3); //hard coded

    //convert the data in tmp to an array of Pixels with length (m * n)
    image.data = new Pixel[image.m * image.n];
    //replacing i, j, k in the asgt with p, q, r to avoid confusion
    for (int y = 0; y < image.n; y++) {
        for (int x = 0; x < image.m; x++) {
            //accesses the r, g, b values in tmp using interlaced indices
            int idx = (y * image.m + x) * 3;
            int r = tmp[idx] / 255.0;
            int g = tmp[idx + 1] / 255.0;
            int b = tmp[idx + 2] / 255.0;

            //accesses Pixels at (x, y) using operator overloading
            image(x, y).r = r;
            image(x, y).g = g;
            image(x, y).b = b;
        }
    }
    return image;
}



void saveImageAsJpeg(const Image& image, const std::string& filename){
    int comp = 100; 
    int quality = 100; //100% quality, no compression
    int ok = stbi_write_jpg(filename.c_str(), image.m, image.n, image.k, image.data, quality);
    return;
}


