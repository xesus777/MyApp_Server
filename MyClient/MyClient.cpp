#include <windows.h>
#include <stdio.h>

int main(int argc, char* argv[]) {
	if (argc < 2) {
		printf("Usage: %s \n", argv[0]);
		return 1;
	}

	HANDLE hSlotServer, hSlotClient;
	int nResponse;
	DWORD dwWrite, dwRead;

	// Создаем свой слот для получения ответа
	hSlotClient = CreateMailslot("\\\\.\\mailslot\\client_slot", 0, MAILSLOT_WAIT_FOREVER, NULL);

	// Открываем слот сервера
	hSlotServer = CreateFile("\\\\.\\mailslot\\server_slot", GENERIC_WRITE,
		FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);

	if (hSlotServer == INVALID_HANDLE_VALUE) {
		printf("Server not found! Make sure server.exe is running.\n");
		CloseHandle(hSlotClient);
		return 1;
	}

	// Отправляем имя файла (argv[1])
	printf("Sending filename: %s\n", argv[1]);
	WriteFile(hSlotServer, argv[1], (DWORD)strlen(argv[1]), &dwWrite, NULL);

	printf("Waiting for server response...\n");
	if (ReadFile(hSlotClient, &nResponse, sizeof(nResponse), &dwRead, NULL)) {
		if (nResponse == -1) {
			printf("Server error: Could not open file.\n");
		}
		else {
			printf("Number of spaces in file: %d\n", nResponse);
		}
	}

	CloseHandle(hSlotServer);
	CloseHandle(hSlotClient);

	printf("Press Enter to exit.");
	getchar();
	return 0;
}
