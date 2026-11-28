#include <iostream>
using namespace std;
int main()
{
	setlocale(LC_ALL, "Russian");
	int a, b;
	cout << "Введите первое целое число: ";
	cin >> a;
	cout << "Введите второе целое число: ";
	cin >> b;
	int c = a * b;
	cout << "Произведение чисел: " << c << endl;
	return 0;
}