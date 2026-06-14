#include <windows.h>
#include <iostream>  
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
    // Автоматическая настройка шрифта и кодировки (исправлено под Юникод)
    CONSOLE_FONT_INFOEX cfi;
    cfi.cbSize = sizeof(cfi);
    cfi.nFont = 0;
    cfi.dwFontSize.X = 0;
    cfi.dwFontSize.Y = 18;
    cfi.FontFamily = FF_DONTCARE;
    cfi.FontWeight = FW_NORMAL;

    // Префикс L исправляет ошибку LPCWSTR
    wcscpy_s(cfi.FaceName, L"Consolas");

    SetCurrentConsoleFontEx(GetStdHandle(STD_OUTPUT_HANDLE), FALSE, &cfi);
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "==================================================\n";
    cout << "       ПОШТОВА СКРИНЬКА - КЛІЄНТ (ВІДПРАВКА)      \n";
    cout << "==================================================\n";

    // Использование OpenFileMappingA (ANSI-версия) убирает конфликт типов строк
    HANDLE hMapFile = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, SHM_NAME);

    if (hMapFile == NULL) {
        cerr << "Помилка: Не знайдено активну скриньку сервера!\n";
        cerr << "Спочатку запустіть Програму-Сервер. Код похибки: " << GetLastError() << "\n";
        system("pause");
        return 1;
    }

    MailboxData* pData = (MailboxData*)MapViewOfFile(hMapFile, FILE_MAP_ALL_ACCESS, 0, 0, 0);

    if (pData == NULL) {
        cerr << "Помилка відображення пам'яті клієнтом!\n";
        CloseHandle(hMapFile);
        return 1;
    }

    cout << "[Клієнт]: Успішно підключено до спільної пам'яті.\n";
    cout << "Введіть текст повідомлення (або 'exit' для виходу):\n\n";

    string input;
    while (true) {
        if (pData->shouldTerminate) {
            cout << "[Клієнт]: Сервер зупинив роботу.\n";
            break;
        }

        cout << "Введіть текст > ";
        getline(cin, input);

        if (input == "exit") {
            pData->shouldTerminate = true;
            break;
        }

        if (pData->hasNewMessage) {
            cout << "[Зачекайте]: Сервер ще не прочитав попереднє повідомлення...\n";
            while (pData->hasNewMessage && !pData->shouldTerminate) {
                Sleep(50);
            }
        }

        size_t length = (input.length() < BOX_SIZE - 1) ? input.length() : BOX_SIZE - 1;
        strncpy_s(pData->message, input.c_str(), length);
        pData->message[length] = '\0';

        pData->hasNewMessage = true;
        cout << "[Клієнт]: Надіслано через Shared Memory!\n\n";
    }

    UnmapViewOfFile(pData);
    CloseHandle(hMapFile);
    return 0;
}