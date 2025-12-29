#include "image_skeleton.hpp"
int main() {
    Image image = loadImageFromFile("otter.jpg");
    saveImageAsJpeg(image, "otter2.jpg");
}