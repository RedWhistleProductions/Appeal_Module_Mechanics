#include <iostream>
#include <string>

// Diagnostic stubs: print the function name without performing any operations.

extern "C" void Debug(bool Enable)
{
    std::cout << "Debug" << std::endl;
}

extern "C" void Set_Paths(std::string Resources)
{
    std::cout << "Set_Paths" << std::endl;
}

extern "C" void Enter(std::string Entity)
{
    std::cout << "Enter" << std::endl;
}

extern "C" void Exit(std::string Entity)
{
    std::cout << "Exit" << std::endl;
}

extern "C" void Update(std::string Entity)
{
    std::cout << "Update" << std::endl;
}

extern "C" void Digital(std::string Entity, std::string Action)
{
    std::cout << "Digital" << std::endl;
}

extern "C" void Analog(std::string Entity, std::string Action, int Value)
{
    std::cout << "Analog" << std::endl;
}

extern "C" void Set(std::string Entity, std::string Key, std::string Value)
{
    std::cout << "Set" << std::endl;
}
