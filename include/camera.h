#ifndef CAMERA_H
#define CAMERA_H

#include "hittable.h"
#include "material.h"
#include <fstream>

class camera{
    public:
        double aspectRatio = 1.0;
        int imageWidth = 100;
        int samplesPerPixel = 10;
        int maxDepth = 10;
        std::string outputFilename = "../images/testImage.ppm";

        void render(const hittable& world){
            initialize();

            std::ofstream imageOutput(outputFilename);

            imageOutput << "P3\n" << imageWidth << " " << imageHeight << "\n255\n";

            // Write image

            for (int lineIndex = 0; lineIndex<imageHeight; lineIndex++){
                std::clog << "\r Rendering - " << ((float)lineIndex/(imageHeight-1))*100 << "%" << std::flush;
                for (int rowIndex = 0; rowIndex<imageWidth; rowIndex++){
                    color pixelColor(0, 0, 0);
                    for (int sample = 0; sample < samplesPerPixel; sample++){
                        ray r = getRay(rowIndex, lineIndex);
                        pixelColor += rayColor(r, maxDepth, world);
                    }
                    writeColor(imageOutput, pixelSamplesScales * pixelColor);
                }
            }

            imageOutput.close();

            std::clog << "\rRender done.            \n" << std::flush;

        }

    private:
        int imageHeight;
        double pixelSamplesScales;
        point3 cameraCenter;
        point3 pixel00Loc;
        vec3 pixelDeltaU;
        vec3 pixelDeltaV;

        void initialize(){

            imageHeight = int(imageWidth/aspectRatio);
            imageHeight = (imageHeight < 1) ? 1 : imageHeight;

            pixelSamplesScales = 1.0 / samplesPerPixel;

            cameraCenter = point3(0, 0, 0);

            // Viewport
            auto focalLength = 1.0;
            auto viewportHeight = 2.0;
            auto viewportWidth = viewportHeight * (double(imageWidth)/imageHeight);

            auto viewportU = vec3(viewportWidth, 0, 0);
            auto viewportV = vec3(0, -viewportHeight, 0);

            pixelDeltaU = viewportU/imageWidth;
            pixelDeltaV = viewportV/imageHeight;

            auto viewportUpperLeft = cameraCenter - vec3(0, 0, focalLength) - viewportU/2 - viewportV/2;
            pixel00Loc = viewportUpperLeft + 0.5*(pixelDeltaU + pixelDeltaV);
        }

        ray getRay(int i, int j) const{
            auto offset = sampleSquare();
            auto pixelSample = pixel00Loc
                             + ((i + offset.x())*pixelDeltaU)
                             + ((j + offset.y())*pixelDeltaV);

            auto rayOrigin = cameraCenter;
            auto rayDirection = pixelSample - rayOrigin;

            return ray(rayOrigin, rayDirection);
        }

        vec3 sampleSquare() const{
            return vec3(randomDouble() - 0.5, randomDouble() - 0.5, 0);
        }

        color rayColor(const ray& r, int depth, const hittable& world) const {
            if (depth <= 0)
                return color(0, 0, 0); 

            hitRecord rec;
    
            if (world.hit(r, interval(0.001, infinity), rec)){
                ray scattered;
                color attenuation;
                if(rec.mat->scatter(r, rec, attenuation, scattered))
                    return attenuation * rayColor(scattered, depth-1, world);
                return color(0, 0, 0);
            }
        
            vec3 unitDirection = normalize(r.direction());
            auto a = 0.5*(unitDirection.y() + 1.0);
            return (1.0-a)*color(1.0, 1.0, 1.0) + a*color(0.5, 0.7, 1.0);
        }
};

#endif