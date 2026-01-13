#include "Header.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <limits>
#include <sstream>
#include <vector>

int menu() {
	int vibor;
	cout << "\n\tВаш выбор : " << endl;
	cout << "1. Задача 1 - ExamTaskC1" << endl;
	cout << "2. Задача 2 - Фигуры" << endl;
	cout << "3. Задача 3 - Работа с автомобилями" << endl;
	cout << "0. Выход" << endl;
	cout << "Выберите задачу: ";
	cin >> vibor;
	return vibor;
}

//1

struct client {
	int id;
	int year;
	int num;
	int hour;
};

void number_one() {
	int n;
	cout << "Введите кол-во строк N: ";
	cin >> n;
	client array[100];
	int t = 0;
	bool ans = false;
	cout << "Введите строчки вида: <Продолжительность занятий (в часах)> <Год> <Номер месяца> <Код клиента>" << endl;
	for (int i = 0; i < n; i++) {
		cin >> array[i].id >> array[i].year >> array[i].num >> array[i].hour;
	}
	int min = n - 1;
	for (int i = n - 1; i >= 0; i--) {
		if (array[i].hour < array[min].hour) min = i;
	}

	cout << "Минимальное кол_во часов: " << array[min].hour << " год: " << array[min].year << " месяц: " << array[min].num;
}

//2

enum figur_tipe {
	circli,
	square,
	segment
};

union figur_data {
	short int r;
	int side;
	float length;
};

struct figur {
	figur_tipe tipe;
	string color;
	figur_data data;
};

void input(figur& fig) {
	setlocale(LC_ALL, "RU");
	cout << "\tВфбери тип фигуры\n";
	cout << "1. Круг" << endl;
	cout << "2. Квадрат" << endl;
	cout << "3. Отрезок" << endl;
	cout << "Ваш выбор: ";

	int vibor;
	cin >> vibor;
	switch (vibor) {
	case 1:
		fig.tipe = circli;
		cout << "Введите цвет: ";
		cin >> fig.color;
		cout << "Введите радиус (short int): ";
		cin >> fig.data.r;
		break;
	case 2 :
		fig.tipe = square;
		cout << "Введите цвет: ";
		cin >> fig.color;
		cout << "Введите длину стороны (int): ";
		cin >> fig.data.side;
		break;
	case 3:
		fig.tipe = segment;
		cout << "Введите цвет: ";
		cin >> fig.color;
		cout << "Введите длину отрезка (float): ";
		cin >> fig.data.length;
		break;
	}
}

void save_in_file(figur* figures, int n, const string& filename) {
	ofstream file(filename);

	for (int i = 0; i < n; i++) {
		file << static_cast<int>(figures[i].tipe) << " ";
		file << figures[i].color << " ";
		switch (figures[i].tipe) {
		case circli:
			file << figures[i].data.r;
			break;
		case square:
			file << figures[i].data.side;
			break;
		case segment:
			file << figures[i].data.length;
			break;
		}
		file << endl;
	}
	file.close();
}

void print(const string& namefile) {
	ifstream file(namefile);
	string p(40, '-');
	cout << "\nСодержимое файла:\n";
	cout << left << setw(10) << "Тип" << setw(15) << "Цвет" << setw(12) << "Параметр" << endl;
	cout << p << endl;

	string s;
	while (getline(file, s)) {
		if (s.empty()) continue;

		istringstream iss(s);
		int tipe;
		string color;
		string param;

		iss >> tipe >> color >> param;

		string tipe_;
		switch (tipe) {
		case 0: tipe_ = "Круг"; break;
		case 1: tipe_ = "Квадрат"; break;
		case 2: tipe_ = "Отрезок"; break;
		default: tipe_ = "Неизвестно";
		}

		cout << left << setw(10) << tipe_ << setw(15) << color << setw(12) << param << endl;
	}
	file.close();
}
void number_two() {
	int n;
	cout << "Введите количество фигур: ";
	cin >> n;

	figur figures[100];
	cout << "Ввод фигур: " << endl;
	for (int i = 0; i < n; i++) {
		input(figures[i]);
	}

	const string file = "хуета_итог_задача2.txt";
	save_in_file(figures, n, file);

	print(file);
}

//3

struct car {
	string marc;
	string model;
	int year;
};

void dobavl(vector <car>& array) {
	cout << "Введите информацию об автомобиле <Марка><Модель><Год выпуска>: " << endl;
	string marc;
	string model;
	int year;
	cin >> marc >> model >> year;
	array.push_back({ marc, model, year });
	cout << "Авто успешно добавленно." << endl;
}

void vivod_info(vector <car>& array) {
	cout << "Введите номер искомого авто: ";
	int i;
	cin >> i;
	cout << "Марка: " << array[i - 1].marc << " модель: " << array[i - 1].model << " год выпуска: " << array[i - 1].year << endl;
}

void cout_marc(vector <car>& array) {
	cout << "Введите искомую марку: ";
	string m;
	cin >> m;
	int count = 0;
	for (int i = 0; i < array.size(); i++) {
		if (array[i].marc == m) count++;
	}
	cout << "Кол-во авто такой марки: " << count << endl;
}

void poisk(vector <car>& array) {
	cout << "Введите диапазод годов выпуска (авто через пробел): ";
	int a, b;
	cin >> a >> b;
	cout << "Авто в данном диапазоне: " << endl;
	int count = 0;
	for (int i = 0; i < array.size(); i++) {
		if (array[i].year >= a && array[i].year <= b) {
			cout << "Марка: " << array[i].marc << " модель: " << array[i].model << " год выпуска: " << array[i].year << endl;
			count++;
		}
	}
	if (count == 0) cout << "К сожаление таких авто нет ;(" << endl;
}

void podsh(vector <car>& array) {
	int sum = 0;
	for (int i = 0; i < array.size(); i++) {
		sum += array[i].year;
	}
	cout << "Средний год выпуска: " << sum / array.size();
}

void number_tree() {
	vector <car> array;
	int vibor;
	do {
		cout << "\n\tЧто вы хотите сделать?" << endl;
		cout << "1 - Добвить автомоиль в список." << endl;
		cout << "2 - Вывод информации од автомобиле (по номеру в списке)." << endl;
		cout << "3 - Подсчет кол-ва авто определенной марки." << endl;
		cout << "4 - Поиск aвто по диапазону годов выпуска." << endl;
		cout << "5 - Подсчет среднего года выпуска всех авто." << endl;
		cout << "0 - Ничего." << endl;
		cout << "Ваш выбор: ";
		cin >> vibor;
		switch (vibor) {
		case 1:
			dobavl(array);
			break;
		case 2:
			vivod_info(array);
			break;
		case 3:
			cout_marc(array);
			break;
		case 4:
			poisk(array);
			break;
		case 5:
			podsh(array);
			break;
		case 0:
			cout << "Пока-пока";
			break;
		}
	} while (vibor != 0);
}