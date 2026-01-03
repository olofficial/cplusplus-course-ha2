#include "image_skeleton.hpp"
#include "image_transformation.hpp"
#include <vector>
int main() {
    //initializing transforms
    std::vector<ImageTransformation*> transforms;

    Image image = loadImageFromFile("otter.jpg");
    
    saveImageAsJpeg(image, "otter2.jpg");
}