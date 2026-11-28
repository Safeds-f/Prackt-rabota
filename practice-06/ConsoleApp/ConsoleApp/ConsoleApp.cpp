#include <clocale>
#include <iostream>
#include <string>
#include <vector>
#include <windows.h>

const int kMaxSize = 50;
const int kMaxValue = 1000000;

/// <summary>
/// Класс «Сортировщик» для сортировки массива целых чисел
/// </summary>
/// <remarks>Исходный массив не изменяется, сортируется его копия</remarks>
class ArraySorter
{
private:
    std::vector<int> original;
    std::vector<int> sorted;

    /// <summary>
    /// Сортирует копию массива методом пузырька
    /// </summary>
    /// <param name="ascending">true — по возрастанию, false — по убыванию</param>
    void sortArray(bool ascending)
    {
        sorted = original;
        int size = static_cast<int>(sorted.size());
        for (int i = 0; i < size - 1; i++)
        {
            bool swapped = false;
            for (int j = 0; j < size - 1 - i; j++)
            {
                bool needSwap = ascending ? sorted[j] > sorted[j + 1]
                    : sorted[j] < sorted[j + 1];
                if (needSwap)
                {
                    int temp = sorted[j];
                    sorted[j] = sorted[j + 1];
                    sorted[j + 1] = temp;
                    swapped = true;
                }
            }
            if (!swapped)
            {
                break;
            }
        }
    }

public:
    /// <summary>
    /// Конструктор по умолчанию: создает сортировщик с пустым массивом
    /// </summary>
    ArraySorter()
    {
    }

    /// <summary>
    /// Конструктор с параметрами: сразу устанавливает массив
    /// </summary>
    /// <param name="arr">Указатель на первый элемент массива</param>
    /// <param name="size">Количество элементов</param>
    ArraySorter(const int* arr, int size)
    {
        setArray(arr, size);
    }

    /// <summary>
    /// Устанавливает массив для сортировки
    /// </summary>
    /// <param name="arr">Указатель на первый элемент массива</param>
    /// <param name="size">Количество элементов</param>
    /// <returns>true, если массив установлен, иначе false</returns>
    bool setArray(const int* arr, int size)
    {
        if (arr == nullptr || size <= 0)
        {
            return false;
        }
        original.assign(arr, arr + size);
        sorted = original;
        return true;
    }

    /// <summary>
    /// Сортирует массив по возрастанию
    /// </summary>
    void sortAscending()
    {
        sortArray(true);
    }

    /// <summary>
    /// Сортирует массив по убыванию
    /// </summary>
    void sortDescending()
    {
        sortArray(false);
    }

    /// <summary>
    /// Возвращает отсортированный массив
    /// </summary>
    /// <returns>Массив после последней сортировки</returns>
    std::vector<int> getSortedArray() const
    {
        return sorted;
    }

    /// <summary>
    /// Возвращает исходный массив
    /// </summary>
    /// <returns>Массив в том виде, в котором он был установлен</returns>
    std::vector<int> getOriginalArray() const
    {
        return original;
    }
};

/// <summary>
/// Удаляет пробелы в начале и в конце строки
/// </summary>
/// <param name="text">Исходная строка</param>
/// <returns>Строка без пробелов по краям</returns>
std::string trim(const std::string& text)
{
    const std::string spaces = " \t\r\n";
    size_t first = text.find_first_not_of(spaces);
    if (first == std::string::npos)
    {
        return "";
    }
    size_t last = text.find_last_not_of(spaces);
    return text.substr(first, last - first + 1);
}

/// <summary>
/// Запрашивает целое число в диапазоне, пока не будет введено допустимое значение
/// </summary>
/// <param name="prompt">Текст запроса</param>
/// <param name="minValue">Минимальное допустимое значение</param>
/// <param name="maxValue">Максимальное допустимое значение</param>
/// <returns>Введенное число</returns>
int readInt(const std::string& prompt, int minValue, int maxValue)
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
        line = trim(line);
        if (line.empty())
        {
            std::cout << "Ошибка: введите число." << std::endl;
            continue;
        }

        size_t pos = 0;
        long long value = 0;
        try
        {
            value = std::stoll(line, &pos);
        }
        catch (...)
        {
            pos = 0;
        }

        if (pos != line.length())
        {
            std::cout << "Ошибка: введите целое число без букв и пробелов." << std::endl;
        }
        else if (value < minValue || value > maxValue)
        {
            std::cout << "Ошибка: число должно быть от " << minValue
                << " до " << maxValue << "." << std::endl;
        }
        else
        {
            return static_cast<int>(value);
        }
    }
}

/// <summary>
/// Выводит массив в одну строку
/// </summary>
/// <param name="title">Подпись перед массивом</param>
/// <param name="arr">Выводимый массив</param>
void printArray(const std::string& title, const std::vector<int>& arr)
{
    std::cout << title << ": ";
    for (size_t i = 0; i < arr.size(); i++)
    {
        std::cout << arr[i];
        if (i + 1 < arr.size())
        {
            std::cout << " ";
        }
    }
    std::cout << std::endl;
}

/// <summary>
/// Запрашивает у пользователя массив и передает его в сортировщик
/// </summary>
/// <param name="sorter">Объект класса ArraySorter</param>
void inputArray(ArraySorter& sorter)
{
    std::string prompt = "Введите количество элементов (1-" + std::to_string(kMaxSize) + "): ";
    int size = readInt(prompt, 1, kMaxSize);
    int numbers[kMaxSize];
    for (int i = 0; i < size; i++)
    {
        numbers[i] = readInt("Элемент " + std::to_string(i + 1) + ": ", -kMaxValue, kMaxValue);
    }
    sorter.setArray(numbers, size);
    printArray("Исходный массив", sorter.getOriginalArray());
}

/// <summary>
/// Выводит меню программы
/// </summary>
void showMenu()
{
    std::cout << std::endl;
    std::cout << "1 - Отсортировать по возрастанию" << std::endl;
    std::cout << "2 - Отсортировать по убыванию" << std::endl;
    std::cout << "3 - Показать исходный массив" << std::endl;
    std::cout << "4 - Ввести новый массив" << std::endl;
    std::cout << "0 - Выход" << std::endl;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::cout << "Программа «Сортировщик» (класс ArraySorter)" << std::endl;

    int demo[] = { 5, -3, 12, 0, 7 };
    ArraySorter demoSorter(demo, 5);
    std::cout << std::endl << "Пример работы класса на массиве из 5 чисел" << std::endl;
    printArray("Исходный массив", demoSorter.getOriginalArray());
    demoSorter.sortAscending();
    printArray("По возрастанию", demoSorter.getSortedArray());
    demoSorter.sortDescending();
    printArray("По убыванию", demoSorter.getSortedArray());

    std::cout << std::endl << "Теперь введите свой массив" << std::endl;
    ArraySorter sorter;
    inputArray(sorter);

    while (true)
    {
        showMenu();
        int choice = readInt("Выберите пункт меню: ", 0, 4);
        if (choice == 0)
        {
            std::cout << "Работа программы завершена." << std::endl;
            break;
        }

        switch (choice)
        {
        case 1:
            sorter.sortAscending();
            printArray("По возрастанию", sorter.getSortedArray());
            break;
        case 2:
            sorter.sortDescending();
            printArray("По убыванию", sorter.getSortedArray());
            break;
        case 3:
            printArray("Исходный массив", sorter.getOriginalArray());
            break;
        case 4:
            inputArray(sorter);
            break;
        }
    }

    return 0;
}
