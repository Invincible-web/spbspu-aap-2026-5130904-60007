#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include "shape.hpp"

namespace vanyugin
{
  class Ellipse: public Shape
  {
  public:
    Ellipse(const point_t& pos, double rx, double ry);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& new_pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Shape* clone() const override;

  private:
    point_t pos_;
    double rx_;
    double ry_;
  };
}

#endif
