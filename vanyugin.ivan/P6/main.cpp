#include <cstddef>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include "../common/base-types.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "../common/triangle.hpp"
#include "composite-shape.hpp"

namespace vanyugin
{
  constexpr int err_invalid_input = 1;
  constexpr int err_invalid_scale = 2;
  constexpr int err_exception = 3;

  void scaleShapeAt(Shape& shape, const point_t& origin, double factor);
  void printCompositeInfo(const CompositeShape& composite);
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

    const vanyugin::Rectangle rect(init_rect);
    const vanyugin::Ellipse ellipse(init_ellipse_pos, init_ellipse_rx, init_ellipse_ry);
    const vanyugin::Triangle triangle(init_tri_a, init_tri_b, init_tri_c);

    vanyugin::CompositeShape composite;
    composite.append(ellipse);
    composite.preappend(rect);
    composite.add(1, triangle);

    std::cout << "--- BEFORE SCALING ---\n";
    vanyugin::printCompositeInfo(composite);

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

    vanyugin::scaleShapeAt(composite, origin, factor);

    std::cout << "\n--- AFTER SCALING ---\n";
    vanyugin::printCompositeInfo(composite);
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

void vanyugin::printCompositeInfo(const CompositeShape& composite)
{
  for (std::size_t i = 0; i < composite.size(); ++i)
  {
    const Shape& item = composite.at(i);
    const double area = item.getArea();
    const rectangle_t frame = item.getFrameRect();

    std::cout << "Shape #" << (i + 1) << ": "
              << "area = " << area << ", "
              << "frame = [width: " << frame.width << ", height: " << frame.height << ", center: (" << frame.pos.x
              << ", " << frame.pos.y << ")]\n";
  }

  const double total_area = composite.getArea();
  const rectangle_t total_frame = composite.getFrameRect();

  std::cout << "Total area: " << total_area << "\n";
  std::cout << "Total frame: [width: " << total_frame.width << ", height: " << total_frame.height << ", center: ("
            << total_frame.pos.x << ", " << total_frame.pos.y << ")]\n";
}
