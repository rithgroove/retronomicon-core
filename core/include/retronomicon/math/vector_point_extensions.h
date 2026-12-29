#pragma once

#include "point.h"
#include "vec2.h"

namespace retronomicon::math {

inline Point operator+(const Point& point, const Vec2& offset) noexcept {
    return Point{point.getX() + offset.x, point.getY() + offset.y};
}

inline Point operator-(const Point& point, const Vec2& offset) noexcept {
    return Point{point.getX() - offset.x, point.getY() - offset.y};
}

inline Vec2 operator+(const Vec2& vector, const Point& point) noexcept {
    return vector + point.toVec2();
}

inline Vec2 operator-(const Vec2& vector, const Point& point) noexcept {
    return vector - point.toVec2();
}

} // namespace retronomicon::math
