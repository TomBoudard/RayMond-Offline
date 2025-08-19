#ifndef VEC3_H
#define VEC3_H

class vec3{
    public:
        double coords[3];

        vec3(): coords{0, 0, 0} {}
        vec3(double x, double y, double z): coords{x, y, z} {}

        double x() const {return coords[0];}
        double y() const {return coords[1];}
        double z() const {return coords[2];}

        vec3 operator-() const {return vec3(-coords[0], -coords[1], -coords[2]);}
        double operator[](int i) const {return coords[i];}
        double& operator[](int i) {return coords[i];}

        vec3& operator+=(const vec3& v) {
            coords[0] += v.coords[0];
            coords[1] += v.coords[1];
            coords[2] += v.coords[2];
            return *this;
        }

        vec3& operator*=(double t) {
            coords[0] *= t;
            coords[1] *= t;
            coords[2] *= t;
            return *this;
        }

        vec3& operator/=(double t) {
            return *this *= 1/t;
        }

        double length() const {
            return std::sqrt(lengthSquared());
        }

        double lengthSquared() const {
            return coords[0]*coords[0] + coords[1]*coords[1] + coords[2]*coords[2];
        }

        bool nearZero() const{
            auto s = 1e-8;
            return (std::fabs(coords[0]) < s && std::fabs(coords[1]) < s && std::fabs(coords[2]) < s);
        }

        static vec3 random(){
            return vec3(randomDouble(), randomDouble(), randomDouble());
        }

        static vec3 random(double min, double max){
            return vec3(randomDouble(min, max), randomDouble(min, max), randomDouble(min, max));
        }
};

using point3 = vec3;

inline std::ostream& operator<<(std::ostream& out, const vec3& v) {
    return out << v.coords[0] << ' ' << v.coords[1] << ' ' << v.coords[2];
}

inline vec3 operator+(const vec3& u, const vec3& v) {
    return vec3(u.coords[0] + v.coords[0], u.coords[1] + v.coords[1], u.coords[2] + v.coords[2]);
}

inline vec3 operator-(const vec3& u, const vec3& v) {
    return vec3(u.coords[0] - v.coords[0], u.coords[1] - v.coords[1], u.coords[2] - v.coords[2]);
}

inline vec3 operator*(const vec3& u, const vec3& v) {
    return vec3(u.coords[0] * v.coords[0], u.coords[1] * v.coords[1], u.coords[2] * v.coords[2]);
}

inline vec3 operator*(double t, const vec3& v) {
    return vec3(t * v.coords[0], t * v.coords[1], t * v.coords[2]);
}

inline vec3 operator*(const vec3& v, double t) {
    return t * v;
}

inline vec3 operator/(const vec3& v, double t) {
    return 1/t * v;
}

inline double dot(const vec3& u, const vec3& v) {
    return u.coords[0] * v.coords[0] + u.coords[1] * v.coords[1] + u.coords[2] * v.coords[2]; 
}

inline vec3 cross(const vec3& u, const vec3& v){
    return  vec3(u.coords[1] * v.coords[2] - u.coords[1], u.coords[2] * v.coords[0] - u.coords[0] * v.coords[2], u.coords[0] * v.coords[1] - u.coords[1] * v.coords[1]);
}

inline vec3 normalize(const vec3& v) {
    return v / v.length();
}

inline vec3 randomUnitVector(){ // IDEA : To  optimize
    while(true){
        auto p = vec3::random(-1, 1);
        auto lensq = p.lengthSquared();
        if (1e-160 < lensq && lensq <= 1) // Avoid small values to become 0 when squared 
            return p / sqrt(lensq);
    }
}

inline vec3 randomOnHemisphere(const vec3& normal){
    vec3 onUnitSphere = randomUnitVector();
    if (dot(onUnitSphere, normal) > 0.0)
        return onUnitSphere;
    else
        return -onUnitSphere;
}

inline vec3 reflect(const vec3& v, const vec3& n){
    return v - 2*dot(v, n)*n;
}

inline vec3 refract(const vec3& v, const vec3& n, double indexRatio){
    auto cosTheta = std::fmin(dot(-v, n), 1.0);
    vec3 rOutParallel = indexRatio * (v + cosTheta*n);
    vec3 rOutPerp = -std::sqrt(std::fabs(1.0 - rOutParallel.lengthSquared()))*n;
    return rOutParallel + rOutPerp;
}

#endif