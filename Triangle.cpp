#include "Triangle.h"
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>

bool Triangle::hasPositiveSides() const noexcept {
  return first > 0.0 && second > 0.0;
}

Triangle::Triangle() noexcept : first(0.0), second(0.0) {}

Triangle::Triangle(double a, double b) : first(0.0), second(0.0) { Init(a, b); }

Triangle::Triangle(const Triangle &other) noexcept
    : first(other.first), second(other.second) {}

Triangle &Triangle::operator=(const Triangle &other) {
  if (this != &other) {
    Init(other.first, other.second);
  }
  return *this;
}

double Triangle::getFirst() const noexcept { return first; }
double Triangle::getSecond() const noexcept { return second; }

void Triangle::setFirst(double value) {
  if (value <= 0.0) {
    throw std::invalid_argument("Катет a повинен бути додатним числом.");
  }
  first = value;
}

void Triangle::setSecond(double value) {
  if (value <= 0.0) {
    throw TriangleLogicError("Катет b повинен бути додатним числом.");
  }
  second = value;
}

void Triangle::Init(double a, double b) {
  setFirst(a);
  try {
    setSecond(b);
  } catch (...) {
    first = 0.0;
    throw;
  }
}

void Triangle::Read() { std::cin >> *this; }

void Triangle::Display() const {
  std::cout << static_cast<std::string>(*this) << std::endl;
}

double Triangle::hypotenuse() const {
  if (!hasPositiveSides()) {
    throw new TriangleStateException(
        "Неможливо обчислити гіпотенузу: об'єкт містить некоректні катети.");
  }
  return std::sqrt(first * first + second * second);
}
std::string Triangle::toString() const {
  return static_cast<std::string>(*this);
}

Triangle::operator std::string() const {
  std::ostringstream out;
  out << std::fixed << std::setprecision(2);
  out << "Triangle{a=" << first << ", b=" << second;
  if (hasPositiveSides()) {
    out << ", c = " << hypotenuse();
  } else {
    out << ", c = невизначено";
  }
  out << "}";
  return out.str();
}

Triangle &Triangle::operator++() noexcept {
  ++first;
  return *this;
}

Triangle Triangle::operator++(int) noexcept {
  Triangle copy(*this);
  second += 1.0;
  return copy;
}

Triangle &Triangle::operator--() {
  setFirst(first - 1.0);
  return *this;
}

Triangle Triangle::operator--(int) {
  Triangle copy(*this);
  setSecond(second - 1.0);
  return copy;
}

std::istream &operator>>(std::istream &in, Triangle &triangle) {
  double a, b;
  std::cout << "Введіть катет a: ";
  if (!(in >> a))
    throw std::runtime_error("Помилка введення катета a.");
  std::cout << "Введіть катет b: ";
  if (!(in >> b))
    throw std::runtime_error("Помилка введення катета b.");
  triangle.Init(a, b);
  return in;
}

std::ostream &operator<<(std::ostream &out, const Triangle &triangle) {
  try {
    out << static_cast<std::string>(triangle);
  } catch (TriangleStateException *ex) {
    out << "Triangle{a=" << triangle.first << ", b=" << triangle.second
        << ", помилка=\"" << ex->what() << "\"}";
    delete ex;
  }
  return out;
}

Triangle makeTriangle(double a, double b) {
  try {
    return Triangle(a, b);
  } catch (const std::exception &ex) {
    std::cerr << "makeTriangle(): " << ex.what() << std::endl;
    std::exit(EXIT_FAILURE);
  }
}

void demonstrateBadException() { throw std::bad_exception(); }