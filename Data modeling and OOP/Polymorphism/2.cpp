
#include <iostream>
#include <numbers>
#include <string>

class Shape {
 public:
  virtual ~Shape() = default;

  virtual double calculateArea() const = 0;
  virtual std::string getName() const = 0;
};

class Circle : public Shape {
 public:
  explicit Circle(double radius) : radius_(radius) {}

  double calculateArea() const override {
    return std::numbers::pi * radius_ * radius_;
  }

  std::string getName() const override {
    return "Круг";
  }

 private:
  double radius_;
};

class Rectangle : public Shape {
 public:
  Rectangle(double width, double height)
      : width_(width), height_(height) {}

  double calculateArea() const override {
    return width_ * height_;
  }

  std::string getName() const override {
    return "Прямоугольник";
  }

 private:
  double width_;
  double height_;
};

class Triangle : public Shape {
 public:
  Triangle(double base, double height)
      : base_(base), height_(height) {}

  double calculateArea() const override {
    return base_ * height_ / 2.0;
  }

  std::string getName() const override {
    return "Треугольник";
  }

 private:
  double base_;
  double height_;
};

void runApplication() {
  int choice = 0;

  std::cout << "=== Калькулятор площадей ===\n"
            << "1. Круг\n"
            << "2. Прямоугольник\n"
            << "3. Треугольник\n"
            << "Выберите фигуру: ";
  std::cin >> choice;

  Shape* shape = nullptr;

  if (choice == 1) {
    double radius;

    std::cout << "Введите радиус: ";
    std::cin >> radius;

    if (radius <= 0) {
      std::cout << "Ошибка: радиус должен быть положительным\n";
      return;
    }

    shape = new Circle(radius);
  } else if (choice == 2) {
    double width;
    double height;

    std::cout << "Введите ширину: ";
    std::cin >> width;

    std::cout << "Введите высоту: ";
    std::cin >> height;

    if (width <= 0 || height <= 0) {
      std::cout << "Ошибка: размеры должны быть положительными\n";
      return;
    }

    shape = new Rectangle(width, height);
  } else if (choice == 3) {
    double base;
    double height;

    std::cout << "Введите основание: ";
    std::cin >> base;

    std::cout << "Введите высоту: ";
    std::cin >> height;

    if (base <= 0 || height <= 0) {
      std::cout << "Ошибка: размеры должны быть положительными\n";
      return;
    }

    shape = new Triangle(base, height);
  } else {
    std::cout << "Ошибка: неизвестная фигура\n";
    return;
  }

  std::cout << "\nФигура: " << shape->getName() << '\n'
            << "Площадь: " << shape->calculateArea() << '\n';

  delete shape;
}

int main() {
  runApplication();
  return 0;
}
