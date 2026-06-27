#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <winnt.h>

void print_error(int error_code)
{
    LPVOID msgBuffer;

    DWORD size = FormatMessageA(
        FORMAT_MESSAGE_ALLOCATE_BUFFER |
            FORMAT_MESSAGE_FROM_SYSTEM |
            FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL,
        error_code,
        MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        (LPSTR)&msgBuffer,
        0,
        NULL);

    if (size == 0)
    {
        printf("Unknown error code: %d\n", error_code);
        return;
    }

    printf("WSA error %d: %s", error_code, (char *)msgBuffer);

    LocalFree(msgBuffer);
}

void execute_command()
{
    STARTUPINFO si;
    PROCESS_INFORMATION pi;

    ZeroMemory(&si,sizeof(si));
    ZeroMemory(&pi,sizeof(pi));

    CreateProcessA("D:\\code\\temp_\\my_prompt\\prg.exe", "D:\\code\\temp_\\my_prompt\\prg.exe",
                  NULL, NULL, TRUE, NORMAL_PRIORITY_CLASS, NULL,
                  NULL, &si, &pi);
}

int main(int argc, char const *argv[])
{
    (void)argc;
    (void)argv;

    execute_command();
    
    return EXIT_SUCCESS;
}