#include "image_skeleton.hpp"
#include "image_transformation.hpp"
#include <vector>
int main() {
    //initializing transforms
    std::vector<ImageTransformation*> transforms;

    Image image = loadImageFromFile("otter.jpg");
    
    //populating transforms
    transforms.push_back(new GammaCorrector(0.1));
    transforms.push_back(new GrayScaler);
    transforms.push_back(new GammaCorrector(5));

    //range based for loop, I wanted to learn how to do that
    for (ImageTransformation* t: transforms) {
        (*t).apply(image); //calling apply for the ImageTransformation object t
    }
    saveImageAsJpeg(image, "otter2.jpg");
}