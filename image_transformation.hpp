#ifndef IMAGE_TRANSFORMATION_HPP
#define IMAGE_TRANSFORMATION_HPP
#include "image_skeleton.hpp"
#include <cmath>

//virtual parent class
class ImageTransformation {
    public:
        virtual ~ImageTransformation() = default; //makes the destructor delete the derived classes first to avoid leaks
        virtual void apply(Image& image) = 0; //purely virtual/abstract, must be implemented by derived classes
};

//gamma corrector class
class GammaCorrector : public ImageTransformation {
    private:
        double gamma; //member variable
    public:
        explicit GammaCorrector(double g); //explicit is good practice for single parameter constructors, helps avoid implicit conversion bugs
        void apply(Image& image) override; //overrides the apply method
};

//grayscaler class
class GrayScaler : public ImageTransformation {
    public:
        void apply(Image& image) override;
};

//spatial convolution class, derived from ImageTransformation
class SpatialConvolution : public ImageTransformation {
    protected:
        Image filter; //stores the used filter, in this assignment Laplace/sharpening
    public:
        SpatialConvolution(const Image& f);
        void apply(Image& image) override;
};

//Laplace filter, derived from SpatialConvolution
class LaplaceFilter : public SpatialConvolution {
    public:
        LaplaceFilter();
};

//Sharpening Filter, derived from SpatialConvolution
class SharpeningFilter : public SpatialConvolution {
    public:
        SharpeningFilter();
};
#endif