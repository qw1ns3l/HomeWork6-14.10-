#include <iostream>
const int size = 36;
const int size1 = 18;

void DisplayTable(int arr[size1][size]);
void RandomFill(int arr[size1][size]);
void EmptyFill(int arr[size1][size]);
void CountAllFree(int arr[size1][size]);
void CountWagonFree(int arr[size1][size], int vagon);
void ControlPanel(int arr[size1][size]);
void SelectMode(int arr[size1][size]);

int main()
{
	srand(time(NULL));
	setlocale(LC_ALL, "ru");

	int arr[size1][size];
	int continueWork = 0;

	while (continueWork == 0)
	{
		SelectMode(arr);
		ControlPanel(arr);

		std::cout << "Продолжить с новым пользователем?\n";
		std::cout << "0 - Да\n";
		std::cout << "1 - Нет\n";
		std::cin >> continueWork;
		system("cls");
	}

	return 0;
}

void DisplayTable(int arr[size1][size])
{
	for (int i = 0; i < size1; i++) {
		std::cout << "Вагон " << i + 1 << ": ";
		for (int j = 0; j < size; j++) {
			std::cout << arr[i][j] << " ";
		}
		std::cout << "\n";
	}
}

void RandomFill(int arr[size1][size])
{
	for (int i = 0; i < size1; i++)
	{
		for (size_t j = 0; j < size; j++)
		{
			arr[i][j] = rand() % 2;
		}
	}
	DisplayTable(arr);
}

void EmptyFill(int arr[size1][size])
{
	for (int i = 0; i < size1; i++)
	{
		for (size_t j = 0; j < size; j++)
		{
			arr[i][j] = 0;
		}
	}
	DisplayTable(arr);
}

void CountAllFree(int arr[size1][size])
{
	int total = 0;

	for (size_t i = 0; i < size1; i++)
	{
		for (size_t j = 0; j < size; j++)
		{
			if (arr[i][j] == 0)
			{
				total++;
			}
		}
	}

	std::cout << "Общее количество свободных мест: " << total << "\n";
}

void CountWagonFree(int arr[size1][size], int vagon)
{
	int free = 0;

	for (int i = 0; i < size; i++)
	{
		if (arr[vagon - 1][i] == 0)
		{
			free++;
		}
	}

	std::cout << "Свободных мест в вагоне: " << free << "\n";
}

void ControlPanel(int arr[size1][size])
{
	int vagon = 0;
	int place = 0;
	int choice = 0;

	while (true)
	{
		std::cout << "\nУправление местами:\n";
		std::cout << "1. Забронировать место\n";
		std::cout << "2. Освободить место\n";
		std::cout << "3. Показать таблицу\n";
		std::cout << "4. Показать общее количество свободных мест\n";
		std::cout << "5. Показать свободные места в вагоне\n";
		std::cout << "0. Выйти\n";
		std::cout << "Выберите действие: ";
		std::cin >> choice;

		switch (choice)
		{
		case 0:
			return;

		case 1:
			std::cout << "Номер вагона: ";
			std::cin >> vagon;
			std::cout << "Номер места: ";
			std::cin >> place;

			if (vagon < 1 || vagon > size1 || place < 1 || place > size)
			{
				std::cout << "Ошибка: некорректный ввод!\n";
			}
			else
			{
				arr[vagon - 1][place - 1] = 1;
				std::cout << "Место забронировано\n";
			}
			break;

		case 2:
			std::cout << "Номер вагона: ";
			std::cin >> vagon;
			std::cout << "Номер места: ";
			std::cin >> place;

			if (vagon < 1 || vagon > size1 || place < 1 || place > size)
			{
				std::cout << "Ошибка: некорректный ввод!\n";
			}
			else
			{
				arr[vagon - 1][place - 1] = 0;
				std::cout << "Место освобождено\n";
			}
			break;

		case 3:
			DisplayTable(arr);
			break;

		case 4:
			CountAllFree(arr);
			break;

		case 5:
			std::cout << "Номер вагона: ";
			std::cin >> vagon;

			if (vagon < 1 || vagon > size1)
			{
				std::cout << "Ошибка: неверный номер вагона!\n";
			}
			else
			{
				CountWagonFree(arr, vagon);
			}
			break;

		default:
			std::cout << "Неверный выбор!\n";
			break;
		}
	}
}

void SelectMode(int arr[size1][size])
{
	int mode = 0;

	std::cout << "Выберите режим заполнения:\n";
	std::cout << "1. Случайное заполнение\n";
	std::cout << "2. Все места свободны\n";
	std::cin >> mode;

	if (mode == 1)
	{
		RandomFill(arr);
	}
	else if (mode == 2)
	{
		EmptyFill(arr);
	}
	else
	{
		std::cout << "Неверный выбор, установлен режим по умолчанию (все места свободны)\n";
		EmptyFill(arr);
	}
}