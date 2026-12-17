#include "rectangle.hpp"
#include <stdexcept>

vanyugin::Rectangle::Rectangle(const rectangle_t& rect):
  rect_(rect)
{
  if (rect_.width <= 0.0 || rect_.height <= 0.0)
  {
    throw std::invalid_argument("Rectangle width and height must be positive");
  }
}

double vanyugin::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

rectangle_t vanyugin::Rectangle::getFrameRect() const
{
  return rect_;
}

void vanyugin::Rectangle::move(const point_t& new_pos)
{
  rect_.pos = new_pos;
}

void vanyugin::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void vanyugin::Rectangle::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }
  rect_.width *= factor;
  rect_.height *= factor;
}

Shape* vanyugin::Rectangle::clone() const
{
  return new Rectangle(*this);
}
