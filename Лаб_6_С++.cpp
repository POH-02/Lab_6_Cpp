#include "Header.h"
#include <iostream>
using namespace std;

int main() {
	setlocale(LC_ALL, "RU");

	int task = 0;
	do {
		task = menu();
		switch (task) {
		case 1:
			number_one();
			break;
		case 2:
			number_two();
			break;
		case 3:
			number_tree();
			break;
		case 0:
			cout << "Спасибо за работу.";
			break;
		}
	} while (task != 0);

	return 0;
}