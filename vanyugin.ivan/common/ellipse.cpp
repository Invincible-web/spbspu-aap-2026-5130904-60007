#include "ellipse.hpp"
#include <cmath>
#include <stdexcept>

vanyugin::Ellipse::Ellipse(const point_t& pos, double rx, double ry):
  pos_(pos),
  rx_(rx),
  ry_(ry)
{
  if (rx_ <= 0.0 || ry_ <= 0.0)
  {
    throw std::invalid_argument("Ellipse radii must be positive");
  }
}

double vanyugin::Ellipse::getArea() const
{
  const double pi = std::acos(-1.0);
  return pi * rx_ * ry_;
}

rectangle_t vanyugin::Ellipse::getFrameRect() const
{
  constexpr double diameter_factor = 2.0;
  return {diameter_factor * rx_, diameter_factor * ry_, pos_};
}

void vanyugin::Ellipse::move(const point_t& new_pos)
{
  pos_ = new_pos;
}

void vanyugin::Ellipse::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void vanyugin::Ellipse::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }
  rx_ *= factor;
  ry_ *= factor;
}

Shape* vanyugin::Ellipse::clone() const
{
  return new Ellipse(*this);
}
