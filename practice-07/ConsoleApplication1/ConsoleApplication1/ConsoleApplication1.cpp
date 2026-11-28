#include <clocale>
#include <iostream>
#include <stdexcept>
#include <string>
#include <windows.h>

struct NewtonLaws
{
    static constexpr double kGravity = 9.81;

    static double force(double mass, double acceleration)
    {
        if (mass <= 0)
        {
            throw std::invalid_argument("Масса должна быть больше нуля");
        }
        return mass * acceleration;
    }

    static double acceleration(double force, double mass)
    {
        if (mass <= 0)
        {
            throw std::invalid_argument("Масса должна быть больше нуля");
        }
        return force / mass;
    }

    static double mass(double force, double acceleration)
    {
        if (acceleration == 0)
        {
            throw std::invalid_argument("Ускорение не может быть равно нулю");
        }
        double result = force / acceleration;
        if (result <= 0)
        {
            throw std::invalid_argument("Сила и ускорение должны иметь один знак");
        }
        return result;
    }

    static double weight(double mass, double gravity = kGravity)
    {
        if (mass <= 0)
        {
            throw std::invalid_argument("Масса должна быть больше нуля");
        }
        if (gravity <= 0)
        {
            throw std::invalid_argument("Ускорение свободного падения должно быть больше нуля");
        }
        return mass * gravity;
    }
};

double readDouble(const std::string& prompt)
{
    while (true)
    {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line))
        {
            std::cin.clear();
            continue;
        }

        size_t pos = 0;
        double value = 0;
        try
        {
            value = std::stod(line, &pos);
        }
        catch (...)
        {
            pos = 0;
        }

        while (pos < line.length() && (line[pos] == ' ' || line[pos] == '\r'))
        {
            pos++;
        }
        if (line.empty() || pos != line.length())
        {
            std::cout << "Ошибка: введите число (дробная часть через точку)." << std::endl;
        }
        else
        {
            return value;
        }
    }
}

void showMenu()
{
    std::cout << std::endl;
    std::cout << "1 - Сила (F = m * a)" << std::endl;
    std::cout << "2 - Ускорение (a = F / m)" << std::endl;
    std::cout << "3 - Масса (m = F / a)" << std::endl;
    std::cout << "4 - Вес тела (P = m * g)" << std::endl;
    std::cout << "0 - Выход" << std::endl;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::cout << "Программа «Формулы Ньютона» (структура NewtonLaws)" << std::endl;

    while (true)
    {
        showMenu();
        double choice = readDouble("Выберите пункт меню: ");
        if (choice == 0)
        {
            std::cout << "Работа программы завершена." << std::endl;
            break;
        }

        try
        {
            if (choice == 1)
            {
                double m = readDouble("Масса, кг: ");
                double a = readDouble("Ускорение, м/с^2: ");
                std::cout << "Сила: " << NewtonLaws::force(m, a) << " Н" << std::endl;
            }
            else if (choice == 2)
            {
                double f = readDouble("Сила, Н: ");
                double m = readDouble("Масса, кг: ");
                std::cout << "Ускорение: " << NewtonLaws::acceleration(f, m) << " м/с^2" << std::endl;
            }
            else if (choice == 3)
            {
                double f = readDouble("Сила, Н: ");
                double a = readDouble("Ускорение, м/с^2: ");
                std::cout << "Масса: " << NewtonLaws::mass(f, a) << " кг" << std::endl;
            }
            else if (choice == 4)
            {
                double m = readDouble("Масса, кг: ");
                std::cout << "Вес: " << NewtonLaws::weight(m) << " Н" << std::endl;
            }
            else
            {
                std::cout << "Ошибка: выберите пункт от 0 до 4." << std::endl;
            }
        }
        catch (const std::invalid_argument& error)
        {
            std::cout << "Ошибка: " << error.what() << std::endl;
        }
    }

    return 0;
}
