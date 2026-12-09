// MainProcess.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <windows.h>

int main()
{
	setlocale(LC_ALL, "Russian"
	);

	const wchar_t* eventNames[3] = { L"Global\\MyEvent1", L"Global\\MyEvent2", L"Global\\MyEvent3" };
	HANDLE hEvents[3];

	for (int i = 0; i < 3; ++i) {
		hEvents[i] = CreateEvent(NULL, FALSE, FALSE, eventNames[i]);
		if (hEvents[i] == NULL)
		{
			std::cerr << "Ошибка создания события" << i + 1 << "Код" << GetLastError() << std::endl;
			return 1;
		}
	}

	std::cout << "Главный процесс запущен" << std::endl;

	DWORD waitResult = WaitForMultipleObjects(3, hEvents, FALSE, 10000);

	switch (waitResult) {
	case WAIT_OBJECT_0: std::cout << "Произошло событие 1" << std::endl;
		break;
	case WAIT_OBJECT_0 + 1: std::cout << "Произошло событие 2" << std::endl;
		break;
	case WAIT_OBJECT_0 + 2: std::cout << "Произошло событие 3" << std::endl;
		break;

	case WAIT_TIMEOUT: std::cout << "Тайм-аут!" << std::endl;
		break;
	}


	for (int i = 0; i < 3; ++i)
	{
		CloseHandle(hEvents[i]);
	}

	system("pause");
	return 0;
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
