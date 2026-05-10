#include <Windows.h>
#include <stdio.h>

//typedef struct _PROCESS_INFORMATION {
//	HANDLE hProcess;
//	HANDLE hThread;
//	DWORD dwProcessId;
//	DWORD dwThreadId;
//} PROCESS_INFORMATION; 

int main(int argc, char* argv[]) {
	if (argc < 2) {
		printf("Usage: %s <command_line>\n", argv[0]);
		return 1;
	}
		
	STARTUPINFO si;
	ZeroMemory(&si, sizeof(si));
	si.cb = sizeof(si);

	PROCESS_INFORMATION pi;
	ZeroMemory(&pi, sizeof(pi));

	char cmdLine[512];
	if (argc < 3) {
	sprintf(cmdLine, "%s", argv[1], argv[2]);
	}
	else {
	sprintf(cmdLine, "%s \"%s\"", argv[1], argv[2]);
	}

	// Запуск дочернего процесса
	if (!CreateProcess(NULL, // имя модуля
		cmdLine, // командная строка. Пример: "MyChildProcess". То, что передаётся при запуске программы
		NULL,
		NULL,
		FALSE,
		0,
		NULL,
		NULL,
		&si,
		&pi)
		) {
		printf("Error: %d\n", GetLastError());
		return 1;
	}

	WaitForSingleObject(pi.hProcess, INFINITE); // ждём переход в сигнальное состояние

	CloseHandle(pi.hProcess);
	CloseHandle(pi.hThread);

	printf("Success\n");
}
