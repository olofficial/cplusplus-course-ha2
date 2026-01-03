#include "image_skeleton.hpp"
int main() {
    const double gamma = 0.5;
    Image image = loadImageFromFile("otter.jpg");
    gammaCorrection(image, gamma);
    saveImageAsJpeg(image, "otter2.jpg");
}