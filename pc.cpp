#include <windows.h>
#include <iostream>
#include <string>

void printError(const std::string_view error)
{
    std::cout << error << '\n' << GetLastError();
    std::cin.get();
}

int main()
{
    HANDLE comHandle
    {
        CreateFileA(
            "COM3",
            GENERIC_READ | GENERIC_WRITE,
            0,
            NULL,
            OPEN_EXISTING,
            FILE_ATTRIBUTE_NORMAL,
            NULL
        )
    };

    if (comHandle == INVALID_HANDLE_VALUE)
    {
        printError("Error during com handle creation!");
        return 1;
    }

    DCB dcb{};
    dcb.DCBlength = sizeof(DCB);
    if ( !GetCommState(comHandle, &dcb) )
    {
        printError("Error during getCommState");
        CloseHandle(comHandle);
        return 1;
    }

    dcb.BaudRate = CBR_9600;
    dcb.ByteSize = 8;
    dcb.StopBits = ONESTOPBIT;
    dcb.Parity = NOPARITY;

    if ( !SetCommState(comHandle, &dcb) )
    {
        printError("Error during setCommState");
        CloseHandle(comHandle);
        return 1;
    }

    char val {};
    unsigned long byteRead {};
    int counter {0};
    std::cout << "Starting to read\n";
    while( true )
    {
        BOOL success { ReadFile(comHandle, &val, sizeof(val), &byteRead, NULL) };
        if (!success)
        {
            printError("Error during ReadFile");
            CloseHandle(comHandle);
            return 1;

        }
        if ( byteRead == 0)
        {
            continue;
        }

        ++counter;
        std::cout << "Bytes read: " << byteRead << " Counter: " << counter << '\n';

    }

    return 0;
}


