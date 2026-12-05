#include "plank/math/Vector3.hpp"

#include <print>

int main() {
    plank::math::Vector3 v(4, 4, 5);
    std::println("Points x: {}, y: {}, z: {}.", v.x(), v.y(), v.z());
    return 0;
}
