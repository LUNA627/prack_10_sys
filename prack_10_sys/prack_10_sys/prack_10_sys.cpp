#include <iostream>
#include <windows.h>

using namespace std;


volatile long  h_counter = 0;
volatile long  h_fab = 0;
volatile long  h_fact = 0;

volatile long  h_stress = 0;
bool IsAtiveStrss = false;


int prio1 = 0;
int prio2 = 1;
int prio3 = 2;

DWORD WINAPI ThreadCounter(LPVOID lpParam) {
	long count = 0;
	while (true) {
		for (int i = 0; i < 100000000;i++) {
			count++;
		}
		h_counter++;
	}
	return 0;
 }



DWORD WINAPI ThreadFab(LPVOID lpParam) {
	while (true) {
		long first = 0;
		long second = 1;

		for (int i = 0; i < 100000000; i++) {
			long temp = first + second;
			first = second;
			second = temp;
		}
		h_fab++;
	}
	return 0;
}

DWORD WINAPI ThreadFact(LPVOID lpParam) {
	while (true) {
		long long fact = 1;
		for (int i = 1; i < 100000000; i++) {
			fact *= i;
		}
		h_fact++;
	}
	return 0;
}




DWORD WINAPI ThreadStress(LPVOID lpParam) {
	IsAtiveStrss = true;

	SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);

	DWORD time = GetTickCount();

	while (GetTickCount() - time < 9000) {
		for (int i = 1; i < 20000000; i++) {
			volatile long num = i * i + i * i + sqrt(i);
		}
		h_stress++;
	}

	SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_NORMAL);

	cout << "Приоритет нагрузчика снижен до NORMAL" << endl;


	while (true) {
		Sleep(100);
		h_stress++;
	}


	IsAtiveStrss = false;

	return 0;
}






DWORD WINAPI InfoThread(LPVOID lpParam) {
	long endCounter = 0;
	long endFab = 0;
	long endFact = 0;
	long endStress = 0;

	while (true) {
		Sleep(1000);

		long currentCounter = h_counter;
		long currentFab = h_fab;
		long currentFact = h_fact;
		long currentStress = h_stress;
	
		cout << "Поток 1 (счётчик): " << (currentCounter - endCounter) << " (итераций/сек)" << "ПРИОРИТЕТ: " << prio1 << endl;
		cout << "Поток 2 (Фибоначчи): " << (currentFab - endFab) << " (итераций/сек)" << "ПРИОРИТЕТ: " << prio2 << endl;
		cout << "Поток 3 (Факториал): " << (currentFact - endFact) << " (итераций/сек)" << "ПРИОРИТЕТ: " << prio3 << endl;

		cout << "Поток 4 (Нагрузчик): " << (currentStress - endStress) << " (итераций/сек)" << endl;
		cout << "==============================================================================\n";

		endCounter = currentCounter;
		endFab = currentFab;
		endFact = currentFact;
		endStress = currentStress;

	}
	return 0;
}





HANDLE hThread1 = NULL;
HANDLE hThread2 = NULL;
HANDLE hThread3 = NULL;

HANDLE hThreadStress = NULL;

HANDLE hSressThread = NULL;

HANDLE TInfo = NULL;

int main()
{
	setlocale(0, "RUS");

	hThread1 = CreateThread(NULL, 0, ThreadCounter, NULL, 0, NULL);
	hThread2 = CreateThread(NULL, 0, ThreadFab, NULL, 0, NULL);
	hThread3 = CreateThread(NULL, 0, ThreadFact, NULL, 0, NULL);


	TInfo = CreateThread(NULL, 0, InfoThread, NULL, 0, NULL);

	char choice;


	while (true) {
	
		cout << "r - Приостановить потоки\n";
		cout << "h - Запуситить <Нагрузчик>\n";


		cin >> choice;

		if (choice == 'h') {
			if (IsAtiveStrss == false) {
				hThreadStress = CreateThread(NULL, 0, ThreadStress, NULL, 0, NULL);
			}
		}

		else if (choice == 'r') {
			SuspendThread(hThread1);
			SuspendThread(hThread2);
			SuspendThread(hThread3);
			SuspendThread(TInfo);

			cout << "Выберите поток:\n";
			cout << "1 - Счётчик\n";
			cout << "2 - Фибоначчи\n";
			cout << "3 - Факториал\n";
			cout << "0 - Выход\n";
			cout << "Ваш выбор: ";

			int threadChoice;
			cin >> threadChoice;

			if (threadChoice == 0) {
				break;
			}

			std::cout << "\nВыберите приоритет:\n";
			std::cout << "-2 - Самый низкий\n";
			std::cout << "-1 - Ниже нормального\n";
			std::cout << " 0 - Нормальный\n";
			std::cout << " 1 - Выше нормального\n";
			std::cout << " 2 - Самый высокий\n";
			std::cout << "Ваш выбор: ";

			int prioNum;
			cin >> prioNum;

			HANDLE prioThread = NULL;
			switch (threadChoice) {
			case 1: prioThread = hThread1;
				break;
			case 2: prioThread = hThread2;
				break;
			case 3: prioThread = hThread3;
				break;
			}

			if (threadChoice == 1) {
				prio1 = prioNum;
			}
			else if (threadChoice == 2) {
				prio2 = prioNum;
			}
			else if (threadChoice == 3) {
				prio3 = prioNum;
			}

			SetThreadPriority(prioThread, prioNum);

			cout << "Приоритет у потока: " << threadChoice << " обновлен!" << endl;

			ResumeThread(hThread1);
			ResumeThread(hThread2);
			ResumeThread(hThread3);
			ResumeThread(TInfo);
		}
	}

	


	TerminateThread(hThread1, 0);
	TerminateThread(hThread2, 0);
	TerminateThread(hThread3, 0);
	TerminateThread(TInfo, 0);

	CloseHandle(hThread1);
	CloseHandle(hThread2);
	CloseHandle(hThread3);


	TerminateThread(hSressThread, 0);

	CloseHandle(hSressThread);


	CloseHandle(TInfo);


}

