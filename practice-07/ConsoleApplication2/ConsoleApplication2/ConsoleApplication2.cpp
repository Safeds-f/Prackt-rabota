#include <iostream>
#include <cmath>
#include <stdexcept>

struct RightTriangle {
    static double hypotenuse(double a, double b) {
        if (a <= 0 || b <= 0) {
            throw std::invalid_argument("Катеты должны быть положительными");
        }
        return std::sqrt(a * a + b * b);
    }

    static double legFromHypotenuse(double c, double a) {
        if (c <= 0 || a <= 0) {
            throw std::invalid_argument("Стороны должны быть положительными");
        }
        if (a >= c) {
            throw std::invalid_argument("Катет должен быть меньше гипотенузы");
        }
        return std::sqrt(c * c - a * a);
    }

    static double area(double a, double b) {
        if (a <= 0 || b <= 0) {
            throw std::invalid_argument("Катеты должны быть положительными");
        }
        return a * b / 2.0;
    }

    static double perimeter(double a, double b) {
        if (a <= 0 || b <= 0) {
            throw std::invalid_argument("Катеты должны быть положительными");
        }
        return a + b + hypotenuse(a, b);
    }
};

int main() {
    setlocale(0, "");
    double a, b;
    std::cout << "Введите первый катет: ";
    std::cin >> a;
    std::cout << "Введите второй катет: ";
    std::cin >> b;

    try {
        double c = RightTriangle::hypotenuse(a, b);
        std::cout << "Гипотенуза: " << c << std::endl;
        std::cout << "Второй катет по гипотенузе и первому катету: "
            << RightTriangle::legFromHypotenuse(c, a) << std::endl;
        std::cout << "Площадь: " << RightTriangle::area(a, b) << std::endl;
        std::cout << "Периметр: " << RightTriangle::perimeter(a, b) << std::endl;
    }
    catch (const std::invalid_argument& e) {
        std::cout << "Ошибка: " << e.what() << std::endl;
    }
    return 0;
}
