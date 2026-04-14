#ifndef TRIANGLE_EXCEPTIONS_H
#define TRIANGLE_EXCEPTIONS_H

#include <exception>
#include <stdexcept>
#include <string>

class TriangleLogicError : public std::logic_error {
public:
  explicit TriangleLogicError(const std::string &message) noexcept
      : std::logic_error(message) {}

  virtual ~TriangleLogicError() noexcept {}
};

class TriangleStateException : public std::exception {
private:
  std::string message;

public:
  explicit TriangleStateException(const std::string &value) noexcept
      : message(value) {}

  virtual ~TriangleStateException() noexcept {}

  virtual const char *what() const noexcept override { return message.c_str(); }
};

#endif