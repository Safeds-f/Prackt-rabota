#include <clocale>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <windows.h>
 
const std::string kGenreFile = "genre.txt";
const std::string kThemeFile = "theme.txt";
 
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
/// Задает вопрос и повторяет его, пока пользователь не ответит y или n
/// </summary>
/// <param name="question">Текст вопроса</param>
/// <returns>true, если введено y, иначе false</returns>
bool askYesNo(const std::string& question)
{
    while (true)
    {
        std::cout << question << " (y/n): ";
        std::string answer;
        std::getline(std::cin, answer);
        answer = trim(answer);
        if (answer == "y" || answer == "Y")
        {
            return true;
        }
        if (answer == "n" || answer == "N")
        {
            return false;
        }
        std::cout << "Ошибка: введите y или n." << std::endl;
    }
}
 
/// <summary>
/// Применяет тему оформления консоли
/// </summary>
/// <param name="theme">Тема: light (светлая) или dark (темная)</param>
void applyTheme(const std::string& theme)
{
    if (theme == "light")
    {
        system("color F0"); // ярко-белый фон, черный текст
    }
    else
    {
        system("color 0F"); // черный фон, ярко-белый текст
    }
}
 
/// <summary>
/// Задание 1. Сохраняет в файл и выводит любимый музыкальный жанр
/// </summary>
/// <remarks>Пустая строка и строка только из цифр не принимаются</remarks>
void processMusicGenre()
{
    std::string genre;
    std::ifstream fin(kGenreFile);
    if (fin.is_open())
    {
        std::getline(fin, genre);
        fin.close();
        genre = trim(genre);
    }
 
    if (!genre.empty())
    {
        std::cout << "Любимый музыкальный жанр: " << genre << std::endl;
        if (!askYesNo("Хотите изменить жанр?"))
        {
            return;
        }
    }
 
    while (true)
    {
        std::cout << "Введите любимый музыкальный жанр: ";
        std::getline(std::cin, genre);
        genre = trim(genre);
        if (genre.empty())
        {
            std::cout << "Ошибка: жанр не может быть пустым." << std::endl;
        }
        else if (genre.find_first_not_of("0123456789") == std::string::npos)
        {
            std::cout << "Ошибка: жанр не может состоять только из цифр." << std::endl;
        }
        else if (genre.length() > 50)
        {
            std::cout << "Ошибка: название жанра длиннее 50 символов." << std::endl;
        }
        else
        {
            break;
        }
    }
 
    std::ofstream fout(kGenreFile);
    if (!fout.is_open())
    {
        std::cout << "Ошибка: не удалось сохранить жанр в файл." << std::endl;
        return;
    }
    fout << genre << std::endl;
    fout.close();
    std::cout << "Жанр сохранен: " << genre << std::endl;
}
 
/// <summary>
/// Задание 2. Сохраняет в файл тему оформления консоли и восстанавливает ее при запуске
/// </summary>
/// <remarks>Принимается только выбор 1 (светлая) или 2 (темная)</remarks>
void processConsoleTheme()
{
    std::string theme;
    std::ifstream fin(kThemeFile);
    if (fin.is_open())
    {
        std::getline(fin, theme);
        fin.close();
        theme = trim(theme);
    }
 
    if (theme == "light" || theme == "dark")
    {
        applyTheme(theme);
        std::cout << "Тема оформления: " << (theme == "light" ? "светлая" : "темная") << std::endl;
        if (!askYesNo("Хотите изменить тему?"))
        {
            return;
        }
    }
    else if (!theme.empty())
    {
        std::cout << "Ошибка в файле темы, выберите тему заново." << std::endl;
    }
 
    while (true)
    {
        std::cout << "Выберите тему оформления консоли (1 - светлая, 2 - темная): ";
        std::string choice;
        std::getline(std::cin, choice);
        choice = trim(choice);
        if (choice == "1")
        {
            theme = "light";
            break;
        }
        if (choice == "2")
        {
            theme = "dark";
            break;
        }
        std::cout << "Ошибка: введите 1 или 2." << std::endl;
    }
 
    std::ofstream fout(kThemeFile);
    if (!fout.is_open())
    {
        std::cout << "Ошибка: не удалось сохранить тему в файл." << std::endl;
        return;
    }
    fout << theme << std::endl;
    fout.close();
    applyTheme(theme);
    std::cout << "Тема сохранена: " << (theme == "light" ? "светлая" : "темная") << std::endl;
}
 
int main()
{
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
 
    processConsoleTheme();
    processMusicGenre();
 
    return 0;
}
