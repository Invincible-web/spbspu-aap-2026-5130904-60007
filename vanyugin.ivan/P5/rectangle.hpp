#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace vanyugin
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(const rectangle_t& rect);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& new_pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    rectangle_t rect_;
  };
}

#endif
