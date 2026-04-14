#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "TriangleExceptions.h"
#include <iosfwd>
#include <stdexcept>
#include <string>

class Triangle {
private:
  double first;
  double second;

  bool hasPositiveSides() const noexcept;

public:
  Triangle() noexcept;
  Triangle(double a, double b);
  Triangle(const Triangle &other) noexcept;

  Triangle &operator=(const Triangle &other);
  std::string toString() const;
  double getFirst() const noexcept;
  double getSecond() const noexcept;

  void setFirst(double value);
  void setSecond(double value);

  void Init(double a, double b);
  void Read();
  void Display() const;

  double hypotenuse() const;

  operator std::string() const;

  Triangle &operator++() noexcept;
  Triangle operator++(int) noexcept;
  Triangle &operator--();
  Triangle operator--(int);

  friend std::istream &operator>>(std::istream &in, Triangle &triangle);
  friend std::ostream &operator<<(std::ostream &out, const Triangle &triangle);
};

Triangle makeTriangle(double a, double b);
void demonstrateBadException();

#endif