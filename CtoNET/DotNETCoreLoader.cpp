
// Here we implement the function to load the CLR using the .NET *core*
// hosting APIs.
// After the CLR is loaded, it loads the .NET bridge assembly, which provides
// a table of function pointers that can be used to call .NET methods from C code.

#include <iostream>
#include "CtoNETAPI.h"

#ifndef DOTNET_CORE_UNSUPPORTED

#include <cstdlib>
#include <cassert>
#include <string>
#include <filesystem>

#include <nethost.h>
#include <coreclr_delegates.h>
#include <hostfxr.h>

#ifdef _WIN32
  #include <Windows.h>
  #define STDCALL __cdecl

#else
  #include <dlfcn.h>
  #define STDCALL
  #define MAX_PATH 260
#endif

using InitFn = CtoNETAPI* (STDCALL*)();

typedef struct fxr_api_t {
    hostfxr_initialize_for_runtime_config_fn init;
    hostfxr_get_runtime_delegate_fn get_delegate;
    hostfxr_close_fn close;
} fxr_api_t;


// Pseudo portable dynamic library loading
#ifdef _WIN32
#define STR (x) L##x
void* load_library(const wchar_t* path) {
    return (void*)::LoadLibraryW(path);
}
#else
#define STR(x) x
void* load_library(const char* path) {
    return dlopen(path, RTLD_LAZY | RTLD_LOCAL);
#endif
}

void* get_export(void* handle, const char* name) {
#ifdef _WIN32
    return (void*)::GetProcAddress((HMODULE)handle, name);
#else
    return dlsym(handle, name);
#endif
}

bool load_hostfxr(fxr_api_t *fxr_api)
{
    // Pre-allocate a large buffer for the path to hostfxr
    char_t buffer[MAX_PATH];
    size_t buffer_size = sizeof(buffer) / sizeof(char_t);
    int rc = get_hostfxr_path(buffer, &buffer_size, nullptr);

    if (rc != 0)
    {
        std::cerr << "Failed to get hostfxr path: " << rc << std::endl;
        return false;
    }

    // Load hostfxr and get desired exports
    void *lib = load_library(buffer);
    if (!lib)
    {
        std::cerr << "Failed to load hostfxr library: " << buffer << std::endl;
        return false;
    }

    fxr_api->init = (hostfxr_initialize_for_runtime_config_fn)get_export(lib, "hostfxr_initialize_for_runtime_config");
    fxr_api->get_delegate = (hostfxr_get_runtime_delegate_fn)get_export(lib, "hostfxr_get_runtime_delegate");
    fxr_api->close = (hostfxr_close_fn)get_export(lib, "hostfxr_close");
    if (!fxr_api->init || !fxr_api->get_delegate || !fxr_api->close)
    {
        std::cerr << "Failed to get required exports from hostfxr." << std::endl;
        return false;
    }
    return true;
}

load_assembly_and_get_function_pointer_fn get_dotnet_load_assembly(fxr_api_t *fxr_api, const char_t *config_path)
{
    // Load .NET Core
    void *load_assembly_and_get_function_pointer = nullptr;
    hostfxr_handle cxt = nullptr;
    int rc = fxr_api->init(config_path, nullptr, &cxt);
    if (rc != 0 || cxt == nullptr)
    {
        std::cerr << "Init failed: " << std::hex << std::showbase << rc << std::endl;
        fxr_api->close(cxt);
        return nullptr;
    }

    // Get the load assembly function pointer
    rc = fxr_api->get_delegate(cxt, hdt_load_assembly_and_get_function_pointer, &load_assembly_and_get_function_pointer);
    if (rc != 0 || load_assembly_and_get_function_pointer == nullptr)
        std::cerr << "Get delegate failed: " << std::hex << std::showbase << rc << std::endl;

    fxr_api->close(cxt);
    return (load_assembly_and_get_function_pointer_fn)load_assembly_and_get_function_pointer;
}

CtoNETAPI* LoadDotNETCoreAndBridgeAssembly()
{
    static fxr_api_t fxr_api = { nullptr, nullptr, nullptr };

    // Step 1: Load the hostfxr library and get the required functions
    if (!load_hostfxr(&fxr_api))
    {
        assert(false && "Failure to load_hostfxr()");
        return nullptr;
    }

    // Step 2: Initialize the hostfxr and get the function pointer to load assemblies
    const char_t *config_path = STR("./DotNetLib.runtimeconfig.json");
    load_assembly_and_get_function_pointer_fn load_assembly_and_get_function_pointer = nullptr;
    load_assembly_and_get_function_pointer = get_dotnet_load_assembly(&fxr_api, config_path);

    assert(load_assembly_and_get_function_pointer != nullptr && "Failure: get_dotnet_load_assembly()");

    // Define the path to the .NET assembly and the type/method we want to invoke
    const std::string root_path = std::filesystem::current_path().string() + "/";
    //const std::string dotnetlib_path = root_path + STR("InteropExample.dll");
    //const char_t *dotnet_type = STR("DotNetLib.Lib, InteropExample");
    const std::string dotnetlib_path = root_path + STR("InteropBridge.dll");
    const char_t *dotnet_type = STR("Interop.Bridge, InteropBridge");
    const char_t *dotnet_type_method = STR("InitForDotNETCore");

    std::cout << "Loading managed assembly: " << dotnetlib_path << std::endl;
    std::cout << "Getting function pointer to " << dotnet_type << "." << dotnet_type_method << std::endl;

    // Step 3: Load the assembly and get the function pointer to the InitDelegate method
    void* init_ptr = nullptr;

    int rc1 = load_assembly_and_get_function_pointer(
         dotnetlib_path.c_str(),
         dotnet_type,
         dotnet_type_method,
         "Interop.InitDelegate, InteropBridge",
         nullptr,
         (void**)&init_ptr);
   
    if (rc1 != 0 || !init_ptr)
    {
        std::cerr << "[C] Failed to load assembly or get function pointer because of " << std::hex << rc1 << std::endl;
        return nullptr;
    }

    // Step 4: Call the InitDelegate function to get the CtoNETAPI instance
    return ((InitFn)init_ptr)();
}

#else
CtoNETAPI* LoadDotNETCoreAndBridgeAssembly()
{
    std::cerr << ".NET Core support is disabled." << std::endl;
    return nullptr;
}   
#endif

