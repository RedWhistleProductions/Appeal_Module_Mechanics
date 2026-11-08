#pragma once

#include <stdlib.h>
#include <stdio.h>
#include <string>
#include <iostream>

#ifdef __linux__
    #include <dlfcn.h>

    class Plugin
    {
    private:
        void *handle = 0;
        char *error = nullptr;
        void (*Constructor)() = nullptr;
        void (*Destructor)() = nullptr;

    public:

        Plugin() = default;
        Plugin(const Plugin&) = delete;
        Plugin &operator=(const Plugin&) = delete;
        void Load(std::string File);
        void Unload();
        template<typename T>void Assign(std::string Key, T &func, bool Optional = false);

        ~Plugin();
    };

    template<typename T>
    void Plugin::Assign(std::string Key, T &func, bool Optional)
    {
        dlerror();
        func = nullptr;
        if(!handle) return;
        dlerror();
        void *Value = dlsym(handle, Key.c_str());
        func = reinterpret_cast<T>(Value);
        if ((error = dlerror()) != NULL)
        {
            func = nullptr;
            if(!Optional) std::cout << "Error: " << Key << " not found" << std::endl;
        }
    }


#endif

#ifdef __MINGW32__
#include <windows.h>
#include <iostream>

class Plugin
{
    private:
    HINSTANCE handle = 0;
    char *error = nullptr;
    void (*Constructor)() = nullptr;
    void (*Destructor)() = nullptr;

    public:
    Plugin() = default;
    Plugin(const Plugin&) = delete;
    Plugin &operator=(const Plugin&) = delete;
    void Load(std::string File);
    void Unload();
    template<typename T>
    void Assign(std::string Key, T &func, bool Optional = false);
    ~Plugin();
};

template<typename T>
void Plugin::Assign(std::string Key, T &func, bool Optional)
{
    if(handle != 0){
	func = (T)GetProcAddress(handle, Key.c_str());
}
	else func = nullptr;
}
#endif
