#include "triangle.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

vanyugin::Triangle::Triangle(const point_t& a, const point_t& b, const point_t& c):
  a_(a),
  b_(b),
  c_(c)
{
  constexpr double eps = 1e-9;
  constexpr double half = 0.5;
  const double det = (b_.x - a_.x) * (c_.y - a_.y) - (c_.x - a_.x) * (b_.y - a_.y);
  if (half * std::abs(det) <= eps)
  {
    throw std::invalid_argument("Triangle vertices must not be collinear");
  }
}

double vanyugin::Triangle::getArea() const
{
  constexpr double half = 0.5;
  const double det = (b_.x - a_.x) * (c_.y - a_.y) - (c_.x - a_.x) * (b_.y - a_.y);
  return half * std::abs(det);
}

rectangle_t vanyugin::Triangle::getFrameRect() const
{
  constexpr double half = 0.5;
  const double min_x = std::min({a_.x, b_.x, c_.x});
  const double max_x = std::max({a_.x, b_.x, c_.x});
  const double min_y = std::min({a_.y, b_.y, c_.y});
  const double max_y = std::max({a_.y, b_.y, c_.y});

  const double width = max_x - min_x;
  const double height = max_y - min_y;
  const point_t frame_center = {min_x + width * half, min_y + height * half};

  return {width, height, frame_center};
}

void vanyugin::Triangle::move(const point_t& new_pos)
{
  const point_t center = getCenter();
  move(new_pos.x - center.x, new_pos.y - center.y);
}

void vanyugin::Triangle::move(double dx, double dy)
{
  a_.x += dx;
  a_.y += dy;
  b_.x += dx;
  b_.y += dy;
  c_.x += dx;
  c_.y += dy;
}

void vanyugin::Triangle::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }

  const point_t center = getCenter();
  a_.x = center.x + (a_.x - center.x) * factor;
  a_.y = center.y + (a_.y - center.y) * factor;
  b_.x = center.x + (b_.x - center.x) * factor;
  b_.y = center.y + (b_.y - center.y) * factor;
  c_.x = center.x + (c_.x - center.x) * factor;
  c_.y = center.y + (c_.y - center.y) * factor;
}

point_t vanyugin::Triangle::getCenter() const
{
  constexpr double vertices_count = 3.0;
  return {(a_.x + b_.x + c_.x) / vertices_count, (a_.y + b_.y + c_.y) / vertices_count};
}

Shape* vanyugin::Triangle::clone() const
{
  return new Triangle(*this);
}
