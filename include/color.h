#ifndef COLOR_H
#define COLOR_H

#include "interval.h"
#include "vector3.h"

using color = vec3;

inline double linearToGamma(double linearComponent, double gammaCoefficient){
    if (linearComponent > 0)
        return pow(linearComponent, 1.0/gammaCoefficient);

        return 0;
}

void writeColor(std::ostream& out, const color& pixelColor) {
    auto r = pixelColor.x();
    auto g = pixelColor.y();
    auto b = pixelColor.z();

    r = linearToGamma(r, 2.2);
    g = linearToGamma(g, 2.2);
    b = linearToGamma(b, 2.2);

    static const interval intensity(0.000, 0.999);
    int rByte = int(256 * intensity.clamp(r));
    int gByte = int(256 * intensity.clamp(g));
    int bByte = int(256 * intensity.clamp(b));

    out << rByte << ' ' << gByte << ' ' << bByte << '\n';
}

#endif