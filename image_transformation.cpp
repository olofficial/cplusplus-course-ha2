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