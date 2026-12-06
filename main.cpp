#include <iostream>
#include <windows.h>

int main(){
    DWORD id = NULL;
    std::cout << '>';
    std::cin >> id;
    if(id == NULL)
    {
        return 1;
    }
    HANDLE process_read = OpenProcess(PROCESS_VM_READ, true, id);
    if(process_read == "NULL"){
        std::cout << GetLastError();
    }
    HANDLE process_wirte = OpenProcess(PROCESS_VM_WRITE|PROCESS_VM_OPERATION, true, id);
    if(process_wirte == "NULL")
    {
        std::cout << GetLastError();
    }
    bool run = true;
    while(run){
        void* hex = NULL;
        int val = NULL;
        std::string opt;
        std::cout << "\n>read\n" << ">write\n" << ">exit\n" << '>';
        std::cin >> opt;
        if(opt == "read")
        {
            std::cout << "\nhex>";
            std::cin >> hex;
            if(hex == NULL)
            {
                break;
            }
            if(ReadProcessMemory(process_read, hex, &val, 4, NULL) == 0)
            {
                std::cout << GetLastError();
            }
            std::cout << val << '\n';
        }
        else if(opt == "write")
        {
            std::cout << "\nhex>";
            std::cin >> hex;
            if(hex == NULL)
            {
                break;
            }
            std::cout << "val>";
            std::cin >> val;
            if(WriteProcessMemory(process_wirte, hex, &val, 4, NULL) == 0)
            {
                std::cout << GetLastError() << '\n';
            }
        }
        else if(opt == "exit")
        {
            run = false;
        }
        else{
            std::cout << "no option\n";
        }
    }
    return 0;
}