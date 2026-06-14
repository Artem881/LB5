#include <windows.h>
#include <iostream>  
#include <conio.h>
#include <string>

using namespace std; 

#define SHM_NAME "Local\\MyMailboxSharedMemory"
#define BOX_SIZE 1024

struct MailboxData {
    char message[BOX_SIZE];
    bool hasNewMessage;
    bool shouldTerminate;
};

int main() {
    CONSOLE_FONT_INFOEX cfi;
    cfi.cbSize = sizeof(cfi);
    cfi.nFont = 0;
    cfi.dwFontSize.X = 0;
    cfi.dwFontSize.Y = 18;
    cfi.FontFamily = FF_DONTCARE;
    cfi.FontWeight = FW_NORMAL;

    wcscpy_s(cfi.FaceName, L"Consolas");

    SetCurrentConsoleFontEx(GetStdHandle(STD_OUTPUT_HANDLE), FALSE, &cfi);
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "==================================================\n";
    cout << "       ПОШТОВА СКРИНЬКА - СЕРВЕР (ЧИТАННЯ)        \n";
    cout << "==================================================\n";

    HANDLE hMapFile = CreateFileMappingA(
        INVALID_HANDLE_VALUE,
        NULL,
        PAGE_READWRITE,
        0,
        sizeof(MailboxData),
        SHM_NAME
    );

    if (hMapFile == NULL) {
        cerr << "Помилка створення File Mapping! Код: " << GetLastError() << "\n";
        return 1;
    }

    MailboxData* pData = (MailboxData*)MapViewOfFile(hMapFile, FILE_MAP_ALL_ACCESS, 0, 0, 0);

    if (pData == NULL) {
        cerr << "Помилка MapViewOfFile! Код: " << GetLastError() << "\n";
        CloseHandle(hMapFile);
        return 1;
    }

    pData->hasNewMessage = false;
    pData->shouldTerminate = false;
    memset(pData->message, 0, BOX_SIZE);

    cout << "[Сервер]: Скриньку створено у спільній пам'яті (Shared Memory).\n";
    cout << "Очікування повідомлень... (Натисніть ESC у цьому вікні для виходу)\n\n";

    while (!pData->shouldTerminate) {
        if (pData->hasNewMessage) {
            cout << "[Нове повідомлення]: " << pData->message << "\n";
            pData->hasNewMessage = false;
        }

        if (_kbhit()) {
            if (_getch() == 27) {
                pData->shouldTerminate = true;
                break;
            }
        }
        Sleep(100);
    }

    cout << "\n[Сервер]: Завершення роботи та очищення пам'яті...\n";
    UnmapViewOfFile(pData);
    CloseHandle(hMapFile);
    return 0;
}

