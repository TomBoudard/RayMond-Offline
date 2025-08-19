#ifndef RAYMOND_H
#define RAYMOND_H

#include <cmath>
#include <random>
#include <iostream>
#include <limits>
#include <memory>
#include <string>

// C++ Std Usings

using std::make_shared;
using std::shared_ptr;

// Constant

const double infinity = std::numeric_limits<double>::infinity();
const double pi = 3.1415926535897932385;

// Utility functions

inline double degreesToRadians(double degrees){
    return degrees*pi/180.0;
}

inline double randomDouble(){
    static std::uniform_real_distribution<double> distribution(0.0, 1.0);
    static std::mt19937 generator;
    return distribution(generator);
}

inline double randomDouble(double min, double max){
    return min + (max-min)*randomDouble();
}

// Common headers

#include "color.h"
#include "interval.h"
#include "ray.h"
#include "vector3.h"

#endif