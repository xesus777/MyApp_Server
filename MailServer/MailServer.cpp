#include <windows.h>
#include <stdio.h>

int count_spaces(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) return -1;

    int count = 0;
    int ch;
    while ((ch = fgetc(file)) != EOF) {
        if (ch == ' ') count++;
    }
    fclose(file);
    return count;
}

int main() {
    HANDLE hSlotServer, hSlotClient;
    char fileName[MAX_PATH];
    DWORD dwRead, dwWrite;

    hSlotServer = CreateMailslot("\\\\.\\mailslot\\server_slot", 0, MAILSLOT_WAIT_FOREVER, NULL);
    if (hSlotServer == INVALID_HANDLE_VALUE) return 1;

    printf("Server is running. Waiting for filename...\n");

    if (ReadFile(hSlotServer, fileName, sizeof(fileName), &dwRead, NULL)) {
        fileName[dwRead] = '\0'; 
        printf("Received request for file: %s\n", fileName);

        int result = count_spaces(fileName);

        Sleep(200);

        hSlotClient = CreateFile("\\\\KB37-212-C02\\mailslot\\client_slot", GENERIC_WRITE,
            FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);

        if (hSlotClient != INVALID_HANDLE_VALUE) {
            WriteFile(hSlotClient, &result, sizeof(result), &dwWrite, NULL);
            printf("Sent response: %d\n", result);
            CloseHandle(hSlotClient);
        }
        else {
            printf("Error: Could not connect to client slot.\n");
        }
    }

    CloseHandle(hSlotServer);
    printf("Press Enter to exit.");
    getchar();
    return 0;
}
