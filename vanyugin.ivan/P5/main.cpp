#include <algorithm>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include "../common/base-types.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "../common/triangle.hpp"

namespace vanyugin
{
  constexpr int err_invalid_input = 1;
  constexpr int err_invalid_scale = 2;
  constexpr int err_exception = 3;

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
    constexpr rectangle_t init_rect = {4.0, 2.0, {1.0, 1.0}};
    constexpr point_t init_ellipse_pos = {-2.0, 3.0};
    constexpr double init_ellipse_rx = 3.0;
    constexpr double init_ellipse_ry = 1.5;
    constexpr point_t init_tri_a = {0.0, 0.0};
    constexpr point_t init_tri_b = {4.0, 0.0};
    constexpr point_t init_tri_c = {1.0, 3.0};

    vanyugin::Rectangle rect(init_rect);
    vanyugin::Ellipse ellipse(init_ellipse_pos, init_ellipse_rx, init_ellipse_ry);
    vanyugin::Triangle triangle(init_tri_a, init_tri_b, init_tri_c);

    constexpr std::size_t count = 3;
    Shape* shapes[count] = {&rect, &ellipse, &triangle};

    std::cout << "--- BEFORE SCALING ---\n";
    vanyugin::printShapesInfo(shapes, count);

    std::cout << "\nEnter scaling center (x y) and scale factor: ";
    point_t origin{0.0, 0.0};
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

void vanyugin::scaleShapeAt(Shape& shape, const point_t& origin, double factor)
{
  if (factor <= 0.0)
  {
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

void vanyugin::scaleAllShapes(Shape* const* shapes, std::size_t count, const point_t& origin, double factor)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    scaleShapeAt(*shapes[i], origin, factor);
  }
}

rectangle_t vanyugin::getTotalFrameRect(const Shape* const* shapes, std::size_t count)
{
  constexpr double half = 0.5;
  const rectangle_t first = shapes[0]->getFrameRect();
  double min_x = first.pos.x - first.width * half;
  double max_x = first.pos.x + first.width * half;
  double min_y = first.pos.y - first.height * half;
  double max_y = first.pos.y + first.height * half;

  for (std::size_t i = 1; i < count; ++i)
  {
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

void vanyugin::printShapesInfo(const Shape* const* shapes, std::size_t count)
{
  double total_area = 0.0;

  for (std::size_t i = 0; i < count; ++i)
  {
    const double area = shapes[i]->getArea();
    const rectangle_t frame = shapes[i]->getFrameRect();
    total_area += area;

    std::cout << "Shape #" << (i + 1) << ": "
              << "area = " << area << ", "
              << "frame = [width: " << frame.width << ", height: " << frame.height << ", center: (" << frame.pos.x
              << ", " << frame.pos.y << ")]\n";
  }

  const rectangle_t total_frame = getTotalFrameRect(shapes, count);
  std::cout << "Total area: " << total_area << "\n";
  std::cout << "Total frame: [width: " << total_frame.width << ", height: " << total_frame.height << ", center: ("
            << total_frame.pos.x << ", " << total_frame.pos.y << ")]\n";
}
