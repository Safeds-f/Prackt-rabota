#include <clocale>
#include <iostream>
/// <summary>
/// Вычисляет периметр квадрата
/// </summary>
/// <param name="side">Длина стороны квадрата</param>
/// <returns>Периметр квадрата</returns>
/// <remarks>Если длина стороны не больше нуля, возвращает -1</remarks>
double calculateSquarePerimeter(double side)
{
    if (side <= 0)
    {
        return -1; // недопустимая длина стороны
    }
    return 4 * side;
}
/// <summary>
/// Выводит длину стороны квадрата и его периметр
/// </summary>
/// <param name="side">Длина стороны квадрата</param>
void printSquarePerimeter(double side)
{
    double perimeter = calculateSquarePerimeter(side);
    std::cout << "Сторона = " << side;
    if (perimeter < 0)
    {
        std::cout << " -> ошибка: длина стороны должна быть больше нуля" << std::endl;
    }
    else
    {
        std::cout << " -> периметр = " << perimeter << std::endl;
    }
}
int main()
{
    setlocale(LC_ALL, "Russian");
    printSquarePerimeter(5);
    printSquarePerimeter(2.5);
    printSquarePerimeter(12);
    printSquarePerimeter(-3);
    return 0;
}
