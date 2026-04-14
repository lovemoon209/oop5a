#include "Triangle.h"
#include "TriangleExceptions.h"
#include <gtest/gtest.h>

TEST(TriangleTest, ConstructorAndGetters) {
  Triangle t1;
  EXPECT_DOUBLE_EQ(t1.getFirst(), 0.0);
  EXPECT_DOUBLE_EQ(t1.getSecond(), 0.0);

  Triangle t2(3.0, 4.0);
  EXPECT_DOUBLE_EQ(t2.getFirst(), 3.0);
  EXPECT_DOUBLE_EQ(t2.getSecond(), 4.0);
}

TEST(TriangleTest, ToStringExplicitMethod) {
  Triangle t(3.0, 4.0);
  std::string result = t.toString();

  EXPECT_TRUE(result.find("a=3.00") != std::string::npos);
  EXPECT_TRUE(result.find("b=4.00") != std::string::npos);
  EXPECT_TRUE(result.find("c=5.00") != std::string::npos);
}

TEST(TriangleTest, HypotenuseCalculation) {
  Triangle t(3.0, 4.0);
  EXPECT_DOUBLE_EQ(t.hypotenuse(), 5.0);
}

TEST(TriangleTest, SettersAndExceptions) {
  Triangle t;
  EXPECT_THROW(t.setFirst(-1.0), std::invalid_argument);
  EXPECT_THROW(t.setSecond(0.0), TriangleLogicError);
}

TEST(TriangleTest, PointerException) {
  Triangle t;
  try {
    t.hypotenuse();
    FAIL() << "Мав бути виняток TriangleStateException*";
  } catch (TriangleStateException *ex) {
    EXPECT_TRUE(std::string(ex->what()).find("некоректні катети") !=
                std::string::npos);
    delete ex;
  }
}

TEST(TriangleTest, Operators) {
  Triangle t(3.0, 4.0);
  ++t;
  EXPECT_DOUBLE_EQ(t.getFirst(), 4.0);
  t++;
  EXPECT_DOUBLE_EQ(t.getSecond(), 5.0);
}