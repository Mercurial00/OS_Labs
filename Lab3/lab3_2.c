#include <Windows.h>
#include <stdio.h>

#define THREADS_COUNT 20
typedef long long int_64t;

const int OPERATION_COUNT = 100000;

DWORD WINAPI Increment(LPVOID lpParameter) {
	volatile int_64t* pValue = (volatile int_64t*)lpParameter;
	for (int i = 0; i < OPERATION_COUNT; ++i) {
		++(*pValue);
	}
	return 0;
}

DWORD WINAPI Decrement(LPVOID lpParameter) {
	volatile int_64t* pValue = (volatile int_64t*)lpParameter;
	for (int i = 0; i < OPERATION_COUNT; ++i) {
		--(*pValue);
	}
	return 0;
}

int main() {
	volatile int_64t var = 0;
	DWORD retVal;
	printf("Start value: %lld\n", var);

	HANDLE handles[THREADS_COUNT] = { NULL };

	for (int i = 0; i < THREADS_COUNT; i += 2) {
		handles[i] = CreateThread(
			NULL,
			0,
			Increment,
			(LPVOID) &var,
			0,
			NULL
		);
		if (handles[i] == NULL) {
			printf("Failed to create Increment thread: %lu\n", GetLastError());
			for (int j = 0; j < i; ++j) {
				retVal = CloseHandle(handles[j]);
				if (retVal == 0) {
					printf("Error in CloseHandle of thread #%d. Error code: %lu\n", j, GetLastError());
				}
			}
			return 1;
		}

		handles[i + 1] = CreateThread(
			NULL,
			0,
			Decrement,
			(LPVOID) &var,
			0,
			NULL
		);
		if (handles[i + 1] == NULL) {
			printf("Failed to create Decrement thread: %lu\n", GetLastError());
			for (int j = 0; j < i + 1; ++j) {
				retVal = CloseHandle(handles[j]);
				if (retVal == 0) {
					printf("Error in CloseHandle of thread #%d. Error code: %lu\n", j, GetLastError());
				}
			}
			return 1;
		}
	}

	retVal = WaitForMultipleObjects(THREADS_COUNT, handles, TRUE, INFINITE);
	if (retVal != WAIT_OBJECT_0) {
		if (retVal == WAIT_FAILED) {
			printf("WaitForMultipleObjects failed. Error: %lu\n", GetLastError());
		}
		else {
			printf("WaitForMultipleObjects unexpected return: %lu\n", retVal);
		}
		for (int i = 0; i < THREADS_COUNT; ++i) {
			retVal = CloseHandle(handles[i]);
		}
		return 1;
	}

	for (int i = 0; i < THREADS_COUNT; ++i) {
		retVal = CloseHandle(handles[i]);
		if (retVal == 0) {
			printf("Error in CloseHandle of thread #%d. Error code: %lu\n", i, GetLastError());
		}
	}

	printf("End value: %lld\n", var);
}