#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include "base-types.hpp"
#include "shape.hpp"

namespace vanyugin
{
  constexpr int err_invalid_input = 1;
  constexpr int err_invalid_scale = 2;
  constexpr int err_exception = 3;

  class Rectangle: public Shape
  {
  public:
    Rectangle(const rectangle_t& rect);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    rectangle_t rect_;
  };

  class Ellipse: public Shape
  {
  public:
    Ellipse(const point_t& pos, double rx, double ry);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    point_t pos_;
    double rx_;
    double ry_;
  };

  class Triangle: public Shape
  {
  public:
    Triangle(const point_t& a, const point_t& b, const point_t& c);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    point_t a_;
    point_t b_;
    point_t c_;

    point_t getCenter() const;
  };

  void scaleShapeAt(Shape& shape, const point_t& origin, double factor);
  void scaleAllShapes(Shape* const* shapes, std::size_t count, const point_t& origin, double factor);
  rectangle_t getTotalFrameRect(const Shape* const* shapes, std::size_t count);
  void printShapesInfo(const Shape* const* shapes, std::size_t count);
}

int main()
{
  std::cout << std::fixed << std::setprecision(2);

  try
  {
    vanyugin::Rectangle rect({ 4.0, 2.0, { 1.0, 1.0 } });
    vanyugin::Ellipse ellipse({ -2.0, 3.0 }, 3.0, 1.5);
    vanyugin::Triangle triangle({ 0.0, 0.0 }, { 4.0, 0.0 }, { 1.0, 3.0 });

    const std::size_t count = 3;
    Shape* shapes[count] = { &rect, &ellipse, &triangle };

    std::cout << "--- BEFORE SCALING ---\n";
    vanyugin::printShapesInfo(shapes, count);

    std::cout << "\nEnter scaling center (x y) and scale factor: ";
    point_t origin{ 0.0, 0.0 };
    double factor = 0.0;

    if (!(std::cin >> origin.x >> origin.y >> factor))
    {
      std::cerr << "Error: invalid input format.\n";
      return vanyugin::err_invalid_input;
    }

    if (factor <= 0.0)
    {
      std::cerr << "Error: scale factor must be positive.\n";
      return vanyugin::err_invalid_scale;
    }

    vanyugin::scaleAllShapes(shapes, count, origin, factor);

    std::cout << "\n--- AFTER SCALING ---\n";
    vanyugin::printShapesInfo(shapes, count);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << '\n';
    return vanyugin::err_exception;
  }

  return 0;
}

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

void vanyugin::Rectangle::move(const point_t& pos)
{
  rect_.pos = pos;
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
  return { 2.0 * rx_, 2.0 * ry_, pos_ };
}

void vanyugin::Ellipse::move(const point_t& pos)
{
  pos_ = pos;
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

vanyugin::Triangle::Triangle(const point_t& a, const point_t& b, const point_t& c):
  a_(a),
  b_(b),
  c_(c)
{
  const double eps = 1e-9;
  if (getArea() <= eps)
  {
    throw std::invalid_argument("Triangle vertices must not be collinear");
  }
}

double vanyugin::Triangle::getArea() const
{
  return 0.5 * std::abs((b_.x - a_.x) * (c_.y - a_.y) - (c_.x - a_.x) * (b_.y - a_.y));
}

rectangle_t vanyugin::Triangle::getFrameRect() const
{
  double minX = std::min({ a_.x, b_.x, c_.x });
  double maxX = std::max({ a_.x, b_.x, c_.x });
  double minY = std::min({ a_.y, b_.y, c_.y });
  double maxY = std::max({ a_.y, b_.y, c_.y });

  double width = maxX - minX;
  double height = maxY - minY;
  point_t frameCenter = { minX + width / 2.0, minY + height / 2.0 };

  return { width, height, frameCenter };
}

void vanyugin::Triangle::move(const point_t& pos)
{
  point_t center = getCenter();
  move(pos.x - center.x, pos.y - center.y);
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

  point_t center = getCenter();
  a_.x = center.x + (a_.x - center.x) * factor;
  a_.y = center.y + (a_.y - center.y) * factor;
  b_.x = center.x + (b_.x - center.x) * factor;
  b_.y = center.y + (b_.y - center.y) * factor;
  c_.x = center.x + (c_.x - center.x) * factor;
  c_.y = center.y + (c_.y - center.y) * factor;
}

point_t vanyugin::Triangle::getCenter() const
{
  return { (a_.x + b_.x + c_.x) / 3.0, (a_.y + b_.y + c_.y) / 3.0 };
}

void vanyugin::scaleShapeAt(Shape& shape, const point_t& origin, double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }

  point_t initialFramePos = shape.getFrameRect().pos;
  shape.move(origin);
  point_t shiftedFramePos = shape.getFrameRect().pos;

  double dx = (initialFramePos.x - shiftedFramePos.x) * factor;
  double dy = (initialFramePos.y - shiftedFramePos.y) * factor;

  shape.scale(factor);
  shape.move(dx, dy);
}

void vanyugin::scaleAllShapes(Shape* const* shapes, std::size_t count, const point_t& origin, double factor)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    scaleShapeAt(*shapes[i], origin, factor);
  }
}

rectangle_t vanyugin::getTotalFrameRect(const Shape* const* shapes, std::size_t count)
{
  rectangle_t first = shapes[0]->getFrameRect();
  double minX = first.pos.x - first.width / 2.0;
  double maxX = first.pos.x + first.width / 2.0;
  double minY = first.pos.y - first.height / 2.0;
  double maxY = first.pos.y + first.height / 2.0;

  for (std::size_t i = 1; i < count; ++i)
  {
    rectangle_t rect = shapes[i]->getFrameRect();
    minX = std::min(minX, rect.pos.x - rect.width / 2.0);
    maxX = std::max(maxX, rect.pos.x + rect.width / 2.0);
    minY = std::min(minY, rect.pos.y - rect.height / 2.0);
    maxY = std::max(maxY, rect.pos.y + rect.height / 2.0);
  }

  double width = maxX - minX;
  double height = maxY - minY;
  return { width, height, { minX + width / 2.0, minY + height / 2.0 } };
}

void vanyugin::printShapesInfo(const Shape* const* shapes, std::size_t count)
{
  double totalArea = 0.0;

  for (std::size_t i = 0; i < count; ++i)
  {
    double area = shapes[i]->getArea();
    rectangle_t frame = shapes[i]->getFrameRect();
    totalArea += area;

    std::cout << "Shape #" << (i + 1) << ": "<< "area = " << area << ", "
              << "frame = [width: " << frame.width
              << ", height: " << frame.height
              << ", center: (" << frame.pos.x << ", " << frame.pos.y << ")]\n";
  }

  rectangle_t totalFrame = getTotalFrameRect(shapes, count);
  std::cout << "Total area: " << totalArea << "\n";
  std::cout << "Total frame: [width: " << totalFrame.width
            << ", height: " << totalFrame.height
            << ", center: (" << totalFrame.pos.x << ", " << totalFrame.pos.y << ")]\n";
}
