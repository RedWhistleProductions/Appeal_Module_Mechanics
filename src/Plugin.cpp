#include "Plugin.h"

#ifdef __linux__
    void Plugin::Load(std::string File)
    {
        if(handle != 0)
        {
            Unload();
        }
    
        handle = dlopen (File.c_str(), RTLD_LAZY);
        if (!handle) 
        {
            fputs (dlerror(), stderr);
            exit(1);
        }
        else
        {
            // Plugin load messages are intentionally quiet by default. Use module Debug for diagnostics.
        }

        Assign("Constructor", Constructor);
        Assign("Destructor", Destructor);
        if(Constructor != nullptr) Constructor();
    }

    void Plugin::Unload()
    {
        if(handle != 0)
        {
            void (*Destroy)() = reinterpret_cast<void (*)()>(dlsym(handle, "Destructor"));
            if(Destroy != nullptr) Destroy();
            dlclose(handle);
            handle = 0;
        }
        Constructor = nullptr;
        Destructor = nullptr;
    }

    Plugin::~Plugin()
    {
        Unload();
    }

#endif

#ifdef __MINGW32__
    void Plugin::Load(std::string File)
    {
        if(handle != 0)
        {
            Unload();
        }

        // DLL_LOAD_DIR requires a native absolute Windows path.
        std::string native = File;
        for (char& c : native) if (c == '/') c = '\\';
        int length = MultiByteToWideChar(CP_UTF8, 0, native.c_str(), -1, nullptr, 0);
        std::wstring wFile(length, L'\0');
        MultiByteToWideChar(CP_UTF8, 0, native.c_str(), -1, &wFile[0], length);
        handle = LoadLibraryExW(wFile.c_str(),nullptr,LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR|LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
        if (!handle)
        {
            const DWORD Error=GetLastError();
            std::cerr << "Failed to load DLL " << File << ": " << Error << std::endl;
            exit(1);
        }
        else
        {
            // Plugin load messages are intentionally quiet by default. Use module Debug for diagnostics.
        }

        Assign("Constructor", Constructor);
        Assign("Destructor", Destructor);
        if(Constructor != nullptr) Constructor();
    }

    void Plugin::Unload()
    {
        if(handle != 0)
        {
            void (*Destroy)() = reinterpret_cast<void (*)()>(GetProcAddress(handle, "Destructor"));
            if(Destroy != nullptr) Destroy();
            FreeLibrary(handle);
            handle = 0;
        }
        Constructor = nullptr;
        Destructor = nullptr;
    }

    Plugin::~Plugin()
    {
        Unload();
    }
#endif

