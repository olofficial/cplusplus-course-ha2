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
    data = nullptr;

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
    data = nullptr;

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
    for (size_t y = 0; y < image.n; y++) {
        for (size_t x = 0; x < image.m; x++) {
            //accesses the r, g, b values in tmp using interlaced indices
            size_t idx = (y * image.m + x) * 3;
            double r = tmp[idx] / 255.0;
            double g = tmp[idx + 1] / 255.0;
            double b = tmp[idx + 2] / 255.0;

            //accesses Pixels at (x, y) using operator overloading
            image(x, y).r = r;
            image(x, y).g = g;
            image(x, y).b = b;
        }
    }
    return image;
}

//clamp function, makes sure that rgb values are in the range [0-255]
unsigned char clamp_scale(double val) {
    if (val < 0.0) {
        return 0;
    }
    if (val > 1.0) {
        return 255;
    }
    return static_cast<unsigned char> ((val * 255.0) + 0.5); //+0.5 to counteract the truncating when casting to int
}

void saveImageAsJpeg(const Image& image, const std::string& filename){
    int quality = 100; //100% quality, no compression

    //validating the image
    if (!image.data) {
        throw ImageSaveException("Can't save empty image!");
    }

    if (image.m <= 0 || image.n <= 0 || image.k != 3) {
        throw ImageSaveException("Invalid image dimensions!");
    }

    //convert Pixel (double [0-1]) to unsigned char [0-255]
    unsigned char* raw_data = new unsigned char[image.m * image.n * 3];

    try {
        for (size_t y = 0; y < image.n; y++) {
            for (size_t x = 0; x < image.m; x++) {
                size_t idx = (y * image.m + x) * 3;
                
                //get Pixel rgb values, scale back to [0-255]            
                //deposit values in interlaced array format
                raw_data[idx] = clamp_scale(image(x, y).r);
                raw_data[idx + 1] = clamp_scale(image(x, y).g);
                raw_data[idx + 2] = clamp_scale(image(x, y).b);
            }
        }
        //write to jpg
        int ok = stbi_write_jpg(filename.c_str(), image.m, image.n, image.k, raw_data, quality);
        
        if (!ok) {
            throw ImageSaveException("Failed to save image!");
        }

        //delete raw_data
        delete[] raw_data;

    } catch(...) {
        //delete the raw data even if an exception occurs
        delete[] raw_data;
        throw;
    }
}