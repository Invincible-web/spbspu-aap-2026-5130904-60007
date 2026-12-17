#include "composite-shape.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

vanyugin::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

vanyugin::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(nullptr),
  size_(0)
{
  if (other.size_ == 0)
  {
    return;
  }

  Shape** const new_shapes = new Shape*[other.size_];
  std::size_t created = 0;

  try
  {
    for (; created < other.size_; ++created)
    {
      new_shapes[created] = other.shapes_[created]->clone();
    }
  }
  catch (...)
  {
    destroyShapes(new_shapes, created);
    throw;
  }

  shapes_ = new_shapes;
  size_ = other.size_;
}

vanyugin::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

vanyugin::CompositeShape::~CompositeShape()
{
  clear();
}

vanyugin::CompositeShape& vanyugin::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape temp(other);
    swap(temp);
  }
  return *this;
}

vanyugin::CompositeShape& vanyugin::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    clear();
    swap(other);
  }
  return *this;
}

double vanyugin::CompositeShape::getArea() const
{
  double total_area = 0.0;
  for (std::size_t i = 0; i < size_; ++i)
  {
    total_area += shapes_[i]->getArea();
  }
  return total_area;
}

rectangle_t vanyugin::CompositeShape::getFrameRect() const
{
  if (empty())
  {
    throw std::logic_error("CompositeShape is empty");
  }

  constexpr double half = 0.5;
  const rectangle_t first_rect = shapes_[0]->getFrameRect();
  double min_x = first_rect.pos.x - first_rect.width * half;
  double max_x = first_rect.pos.x + first_rect.width * half;
  double min_y = first_rect.pos.y - first_rect.height * half;
  double max_y = first_rect.pos.y + first_rect.height * half;

  for (std::size_t i = 1; i < size_; ++i)
  {
    const rectangle_t rect = shapes_[i]->getFrameRect();
    min_x = std::min(min_x, rect.pos.x - rect.width * half);
    max_x = std::max(max_x, rect.pos.x + rect.width * half);
    min_y = std::min(min_y, rect.pos.y - rect.height * half);
    max_y = std::max(max_y, rect.pos.y + rect.height * half);
  }

  const double width = max_x - min_x;
  const double height = max_y - min_y;
  return {width, height, {min_x + width * half, min_y + height * half}};
}

void vanyugin::CompositeShape::move(const point_t& new_pos)
{
  const point_t center = getFrameRect().pos;
  move(new_pos.x - center.x, new_pos.y - center.y);
}

void vanyugin::CompositeShape::move(double dx, double dy)
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    shapes_[i]->move(dx, dy);
  }
}

void vanyugin::CompositeShape::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }

  if (empty())
  {
    return;
  }

  const point_t center = getFrameRect().pos;
  for (std::size_t i = 0; i < size_; ++i)
  {
    const point_t item_pos = shapes_[i]->getFrameRect().pos;
    shapes_[i]->move(center);
    const point_t shifted_pos = shapes_[i]->getFrameRect().pos;

    const double dx = (item_pos.x - shifted_pos.x) * factor;
    const double dy = (item_pos.y - shifted_pos.y) * factor;

    shapes_[i]->scale(factor);
    shapes_[i]->move(dx, dy);
  }
}

Shape* vanyugin::CompositeShape::clone() const
{
  return new CompositeShape(*this);
}

void vanyugin::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void vanyugin::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void vanyugin::CompositeShape::add(std::size_t index, const Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Index out of range in CompositeShape::add");
  }

  Shape* const cloned = shape.clone();
  Shape** new_shapes = nullptr;

  try
  {
    new_shapes = new Shape*[size_ + 1];
  }
  catch (...)
  {
    delete cloned;
    throw;
  }

  for (std::size_t i = 0; i < index; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  new_shapes[index] = cloned;
  for (std::size_t i = index; i < size_; ++i)
  {
    new_shapes[i + 1] = shapes_[i];
  }

  delete[] shapes_;
  shapes_ = new_shapes;
  ++size_;
}

Shape& vanyugin::CompositeShape::first()
{
  return at(0);
}

const Shape& vanyugin::CompositeShape::first() const
{
  return at(0);
}

Shape& vanyugin::CompositeShape::last()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

const Shape& vanyugin::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

Shape& vanyugin::CompositeShape::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range in CompositeShape::at");
  }
  return *shapes_[index];
}

const Shape& vanyugin::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range in CompositeShape::at");
  }
  return *shapes_[index];
}

Shape& vanyugin::CompositeShape::get(std::size_t index)
{
  return *shapes_[index];
}

const Shape& vanyugin::CompositeShape::get(std::size_t index) const
{
  return *shapes_[index];
}

void vanyugin::CompositeShape::remove(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Index out of range in CompositeShape::remove");
  }

  if (size_ == 1)
  {
    clear();
    return;
  }

  Shape** const new_shapes = new Shape*[size_ - 1];
  for (std::size_t i = 0; i < index; ++i)
  {
    new_shapes[i] = shapes_[i];
  }
  for (std::size_t i = index + 1; i < size_; ++i)
  {
    new_shapes[i - 1] = shapes_[i];
  }

  delete shapes_[index];
  delete[] shapes_;
  shapes_ = new_shapes;
  --size_;
}

void vanyugin::CompositeShape::dropFirst()
{
  remove(0);
}

void vanyugin::CompositeShape::dropLast()
{
  if (empty())
  {
    throw std::out_of_range("CompositeShape is empty");
  }
  remove(size_ - 1);
}

void vanyugin::CompositeShape::clear() noexcept
{
  destroyShapes(shapes_, size_);
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t vanyugin::CompositeShape::size() const noexcept
{
  return size_;
}

bool vanyugin::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void vanyugin::CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
}

void vanyugin::CompositeShape::destroyShapes(Shape** arr, std::size_t count) noexcept
{
  for (std::size_t i = 0; i < count; ++i)
  {
    delete arr[i];
  }
  delete[] arr;
}
