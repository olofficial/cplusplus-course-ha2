#include "image_transformation.hpp"
#include <stdexcept>

//takes parameter g and passes it to member variable gamma
GammaCorrector::GammaCorrector(double g) : gamma(g) {
    if (gamma <= 0.0) {
        throw std::invalid_argument("gamma must be larger than zero!");
    }
}

//derived apply method for GammaCorrector
void GammaCorrector::apply(Image& image) {
    for (size_t y = 0; y < image.n; y++) {
        for (size_t x = 0; x < image.m; x++) {
            //get Pixel rgb values, apply gamma correction
            image(x, y).r = std::pow(image(x, y).r, gamma);
            image(x, y).g = std::pow(image(x, y).g, gamma);
            image(x, y).b = std::pow(image(x, y).b, gamma);
        }
    }
}

//derived apply method for Grayscaler
void GrayScaler::apply(Image& image) {
    for (size_t y = 0; y < image.n; y++) {
        for (size_t x = 0; x < image.m; x++) {
            //rgb -> gray transformation
            double gray = 0.2126 * image(x, y).r + 0.7152 * image(x, y).g + 0.0722 * image(x, y).b;
            //get Pixel rgb values, apply grayscale
            image(x, y).r = gray;
            image(x, y).g = gray;
            image(x, y).b = gray;
        }
    }
}

//constructor
SpatialConvolution::SpatialConvolution(const Image& f) : filter(f) {
    //filter is a copy of f
}

void SpatialConvolution::apply(Image& image) {
    //deep copy of image during convolution filter application
    Image image_temp = image;
    //iterating over image
    for (size_t y = 0; y < image.n; y++) {
        for (size_t x = 0; x < image.m; x++) {
            //defining channel sums for pixel (x, y), corresponds to (m, n) in eq. 3
            double sum_r = 0.0;
            double sum_g = 0.0;
            double sum_b = 0.0;
            //uses floor division to get K and L
            size_t K = filter.m / 2;
            size_t L = filter.n / 2;
            //iterating over filter for each pixel in image
            for (int i = -L; i <= L; i++) {
                for (int j = -K; j <= K; j++) {
                    //uses the temporary variables img_x, img_y to get the image pixels around (x, y)
                    int img_y = static_cast<int>(y) + i;
                    int img_x = static_cast<int>(x) + j;
                    
                    //using mirroring to handle boundaries
                    if (img_y < 0) {
                        img_y = -img_y;
                    }
                    if (img_x < 0) {
                        img_x = -img_x;
                    }
                    if (img_y > static_cast<int>(image.n)) {
                        img_y = 2 * (image.n - 1) - img_y;
                    }
                    if (img_x > static_cast<int>(image.m)) {
                        img_x = 2 * (image.m - 1) - img_x;
                    }
                    
                    //non-negative filter indices
                    int k_i = i + L;
                    int k_j = j + K;

                    //applying filter on channel by channel basis
                    sum_r += filter(k_i, k_j).r * image(img_x, img_y).r;
                    sum_g += filter(k_i, k_j).g * image(img_x, img_y).g;
                    sum_b += filter(k_i, k_j).b * image(img_x, img_y).b;
                }
            }
            //overwriting rgb values for image
            image_temp(x, y).r = sum_r;
            image_temp(x, y).g = sum_g;
            image_temp(x, y).b = sum_b;
        }
    }
    //copy temp data to image data
    for (size_t y = 0; y < image.n; y++) {
        for (size_t x = 0; x < image.m; x++) {
            image(x, y).r = image_temp(x, y).r;
            image(x, y).g = image_temp(x, y).g;
            image(x, y).b = image_temp(x, y).b;
        }
    }

    //cleaning temporary Pixel data
    delete[] image_temp.data;
}

LaplaceFilter::LaplaceFilter() : SpatialConvolution(filter) {
    //3x3 filter with 3 channels (rgb)
    size_t m = 3;
    size_t n = 3;
    size_t k = 3;

    //initializing
    Image filter;
    filter.m = m;
    filter.n = n;
    filter.k = k;
    filter.data = new Pixel[m * n];

    //hardcoding filter values
    filter(0, 0).r = 0;
    filter(2, 0).r = 0;
    filter(0, 2).r = 0;
    filter(2, 2).r = 0;

    filter(0, 1).r = -1;
    filter(2, 1).r = -1;
    filter(1, 0).r = -1;
    filter(1, 2).r = -1;

    filter(1, 1).r = 4;

    //I could just have applied the red filter on each channel, but I thought that copying the filter over to green and blue was more readable
    for (size_t y = 0; y < filter.n; y++) {
        for (size_t x = 0; x < filter.m; x++) {
            filter(x, y).g = filter(x, y).r;
            filter(x, y).b = filter(x, y).r;
        }
    }
}