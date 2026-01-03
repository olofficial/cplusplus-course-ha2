#include "image_skeleton.hpp"
#include "image_transformation.hpp"
#include <vector>
int main() {
    Image image = loadImageFromFile("otter.jpg");
    Image image2 = image;
    //Laplace filter
    LaplaceFilter lpf;
    lpf.apply(image);
    saveImageAsJpeg(image, "otter2.jpg");

    //sharpening filter
    SharpeningFilter shf;
    shf.apply(image2);
    saveImageAsJpeg(image2, "otter3.jpg");
}