#include "base-types.hpp"
#include "shape.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace vanyugin {
constexpr int err_invalid_input = 1;
constexpr int err_invalid_scale = 2;
constexpr int err_exception = 3;

class Rectangle : public Shape {
public:
  Rectangle(const rectangle_t &rect);

  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(const point_t &new_pos) override;
  void move(double dx, double dy) override;
  void scale(double factor) override;

private:
  rectangle_t rect_;
};

class Ellipse : public Shape {
public:
  Ellipse(const point_t &pos, double rx, double ry);

  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(const point_t &new_pos) override;
  void move(double dx, double dy) override;
  void scale(double factor) override;

private:
  point_t pos_;
  double rx_;
  double ry_;
};

class Triangle : public Shape {
public:
  Triangle(const point_t &a, const point_t &b, const point_t &c);

  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(const point_t &new_pos) override;
  void move(double dx, double dy) override;
  void scale(double factor) override;

private:
  point_t a_;
  point_t b_;
  point_t c_;

  point_t getCenter() const;
};

void scaleShapeAt(Shape &shape, const point_t &origin, double factor);
void scaleAllShapes(Shape *const *shapes, std::size_t count,
                    const point_t &origin, double factor);
rectangle_t getTotalFrameRect(const Shape *const *shapes, std::size_t count);
void printShapesInfo(const Shape *const *shapes, std::size_t count);
} // namespace vanyugin

int main() {
  std::cout << std::fixed << std::setprecision(2);

  try {
    constexpr rectangle_t init_rect = {4.0, 2.0, {1.0, 1.0}};
    constexpr point_t init_ellipse_pos = {-2.0, 3.0};
    constexpr double init_ellipse_rx = 3.0;
    constexpr double init_ellipse_ry = 1.5;
    constexpr point_t init_tri_a = {0.0, 0.0};
    constexpr point_t init_tri_b = {4.0, 0.0};
    constexpr point_t init_tri_c = {1.0, 3.0};

    vanyugin::Rectangle rect(init_rect);
    vanyugin::Ellipse ellipse(init_ellipse_pos, init_ellipse_rx,
                              init_ellipse_ry);
    vanyugin::Triangle triangle(init_tri_a, init_tri_b, init_tri_c);

    constexpr std::size_t count = 3;
    Shape *shapes[count] = {&rect, &ellipse, &triangle};

    std::cout << "--- BEFORE SCALING ---\n";
    vanyugin::printShapesInfo(shapes, count);

    std::cout << "\nEnter scaling center (x y) and scale factor: ";
    point_t origin{0.0, 0.0};
    double factor = 0.0;

    if (!(std::cin >> origin.x >> origin.y >> factor)) {
      std::cerr << "Error: invalid input format.\n";
      return vanyugin::err_invalid_input;
    }

    if (factor <= 0.0) {
      std::cerr << "Error: scale factor must be positive.\n";
      return vanyugin::err_invalid_scale;
    }

    vanyugin::scaleAllShapes(shapes, count, origin, factor);

    std::cout << "\n--- AFTER SCALING ---\n";
    vanyugin::printShapesInfo(shapes, count);
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << '\n';
    return vanyugin::err_exception;
  }

  return 0;
}

vanyugin::Rectangle::Rectangle(const rectangle_t &rect) : rect_(rect) {
  if (rect_.width <= 0.0 || rect_.height <= 0.0) {
    throw std::invalid_argument("Rectangle width and height must be positive");
  }
}

double vanyugin::Rectangle::getArea() const {
  return rect_.width * rect_.height;
}

rectangle_t vanyugin::Rectangle::getFrameRect() const { return rect_; }

void vanyugin::Rectangle::move(const point_t &new_pos) { rect_.pos = new_pos; }

void vanyugin::Rectangle::move(double dx, double dy) {
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void vanyugin::Rectangle::scale(double factor) {
  if (factor <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }
  rect_.width *= factor;
  rect_.height *= factor;
}

vanyugin::Ellipse::Ellipse(const point_t &pos, double rx, double ry)
    : pos_(pos), rx_(rx), ry_(ry) {
  if (rx_ <= 0.0 || ry_ <= 0.0) {
    throw std::invalid_argument("Ellipse radii must be positive");
  }
}

double vanyugin::Ellipse::getArea() const {
  const double pi = std::acos(-1.0);
  return pi * rx_ * ry_;
}

rectangle_t vanyugin::Ellipse::getFrameRect() const {
  constexpr double diameter_factor = 2.0;
  return {diameter_factor * rx_, diameter_factor * ry_, pos_};
}

void vanyugin::Ellipse::move(const point_t &new_pos) { pos_ = new_pos; }

void vanyugin::Ellipse::move(double dx, double dy) {
  pos_.x += dx;
  pos_.y += dy;
}

void vanyugin::Ellipse::scale(double factor) {
  if (factor <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }
  rx_ *= factor;
  ry_ *= factor;
}

vanyugin::Triangle::Triangle(const point_t &a, const point_t &b,
                             const point_t &c)
    : a_(a), b_(b), c_(c) {
  constexpr double eps = 1e-9;
  if (getArea() <= eps) {
    throw std::invalid_argument("Triangle vertices must not be collinear");
  }
}

double vanyugin::Triangle::getArea() const {
  constexpr double half = 0.5;
  const double det =
      (b_.x - a_.x) * (c_.y - a_.y) - (c_.x - a_.x) * (b_.y - a_.y);
  return half * std::abs(det);
}

rectangle_t vanyugin::Triangle::getFrameRect() const {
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

void vanyugin::Triangle::move(const point_t &new_pos) {
  const point_t center = getCenter();
  move(new_pos.x - center.x, new_pos.y - center.y);
}

void vanyugin::Triangle::move(double dx, double dy) {
  a_.x += dx;
  a_.y += dy;
  b_.x += dx;
  b_.y += dy;
  c_.x += dx;
  c_.y += dy;
}

void vanyugin::Triangle::scale(double factor) {
  if (factor <= 0.0) {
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

point_t vanyugin::Triangle::getCenter() const {
  constexpr double vertices_count = 3.0;
  return {(a_.x + b_.x + c_.x) / vertices_count,
          (a_.y + b_.y + c_.y) / vertices_count};
}

void vanyugin::scaleShapeAt(Shape &shape, const point_t &origin,
                            double factor) {
  if (factor <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }

  const point_t initial_frame_pos = shape.getFrameRect().pos;
  shape.move(origin);
  const point_t shifted_frame_pos = shape.getFrameRect().pos;

  const double dx = (initial_frame_pos.x - shifted_frame_pos.x) * factor;
  const double dy = (initial_frame_pos.y - shifted_frame_pos.y) * factor;

  shape.scale(factor);
  shape.move(dx, dy);
}

void vanyugin::scaleAllShapes(Shape *const *shapes, std::size_t count,
                              const point_t &origin, double factor) {
  for (std::size_t i = 0; i < count; ++i) {
    scaleShapeAt(*shapes[i], origin, factor);
  }
}

rectangle_t vanyugin::getTotalFrameRect(const Shape *const *shapes,
                                        std::size_t count) {
  constexpr double half = 0.5;
  const rectangle_t first = shapes[0]->getFrameRect();
  double min_x = first.pos.x - first.width * half;
  double max_x = first.pos.x + first.width * half;
  double min_y = first.pos.y - first.height * half;
  double max_y = first.pos.y + first.height * half;

  for (std::size_t i = 1; i < count; ++i) {
    const rectangle_t rect = shapes[i]->getFrameRect();
    min_x = std::min(min_x, rect.pos.x - rect.width * half);
    max_x = std::max(max_x, rect.pos.x + rect.width * half);
    min_y = std::min(min_y, rect.pos.y - rect.height * half);
    max_y = std::max(max_y, rect.pos.y + rect.height * half);
  }

  const double width = max_x - min_x;
  const double height = max_y - min_y;
  return {width, height, {min_x + width * half, min_y + height * half}};
}

void vanyugin::printShapesInfo(const Shape *const *shapes, std::size_t count) {
  double total_area = 0.0;

  for (std::size_t i = 0; i < count; ++i) {
    const double area = shapes[i]->getArea();
    const rectangle_t frame = shapes[i]->getFrameRect();
    total_area += area;

    std::cout << "Shape #" << (i + 1) << ": "
              << "area = " << area << ", "
              << "frame = [width: " << frame.width
              << ", height: " << frame.height << ", center: (" << frame.pos.x
              << ", " << frame.pos.y << ")]\n";
  }

  const rectangle_t total_frame = getTotalFrameRect(shapes, count);
  std::cout << "Total area: " << total_area << "\n";
  std::cout << "Total frame: [width: " << total_frame.width
            << ", height: " << total_frame.height << ", center: ("
            << total_frame.pos.x << ", " << total_frame.pos.y << ")]\n";
}
