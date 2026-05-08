#include <windows.h>
#include <stdio.h>

int main() {
    HANDLE hSlotServer, hSlotClient;
    int nSend, nResponse;
    DWORD dwWrite, dwRead;

    hSlotClient = CreateMailslot("\\\\.\\mailslot\\client_slot", 
        0, 
        MAILSLOT_WAIT_FOREVER, 
        NULL);

    hSlotServer = CreateFile("\\\\.\\mailslot\\server_slot", 
        GENERIC_WRITE, 
        FILE_SHARE_READ, 
        NULL, 
        OPEN_EXISTING, 
        0, 
        NULL);

    if (hSlotServer == INVALID_HANDLE_VALUE) {
        printf("Server not found!\n");
        CloseHandle(hSlotClient);
        getchar();
        return 1;
    }

    printf("Input number to send: ");
    scanf("%d", &nSend);

    WriteFile(hSlotServer, 
        &nSend, 
        sizeof(nSend), 
        &dwWrite, 
        NULL);

    printf("Waiting for response...\n");
    ReadFile(hSlotClient, &nResponse, sizeof(nResponse), &dwRead, NULL);
    printf("Server replied: %d\n", nResponse);

    CloseHandle(hSlotServer);
    CloseHandle(hSlotClient);

    printf("Press Enter to exit.");
    while (getchar() != '\n');
    getchar();
    return 0;
}
