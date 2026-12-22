
// This file is part of the CtoNETFramework project.
// Here we implement the function to load the CLR using the .NET Framework
// hosting APIs.
// After the CLR is loaded, it loads the .NET bridge assembly, which provides
// a table of function pointers that can be used to call .NET methods from C code.

#include "CtoNETAPI.h"

#ifdef _WIN32 // the .NET Framework only exists on Windows
#include <windows.h>
#include <metahost.h>
#include <filesystem>
#include <string>

CtoNETAPI* LoadDotNETFrameworkAndBridgeAssembly()
{
    HMODULE mscoree = LoadLibraryW(L"mscoree.dll");
    if (!mscoree) return nullptr;

    auto createInstance = (CLRCreateInstanceFnPtr)GetProcAddress(mscoree, "CLRCreateInstance");
    if (!createInstance) return nullptr;

    ICLRMetaHost* metaHost = nullptr;
    ICLRRuntimeInfo* runtimeInfo = nullptr;
    ICLRRuntimeHost* runtimeHost = nullptr;

    HRESULT hr = createInstance(CLSID_CLRMetaHost, IID_ICLRMetaHost, (void**)&metaHost);
    if (FAILED(hr)) return nullptr;

    hr = metaHost->GetRuntime(L"v4.0.30319", IID_ICLRRuntimeInfo, (void**)&runtimeInfo);
    if (FAILED(hr)) return nullptr;

    hr = runtimeInfo->GetInterface(CLSID_CLRRuntimeHost, IID_ICLRRuntimeHost, (void**)&runtimeHost);
    if (FAILED(hr)) return nullptr;

    hr = runtimeHost->Start();
    if (FAILED(hr)) return nullptr;

    const std::filesystem::path assembly = std::filesystem::current_path() / "CtoNET-CLR" / "net48" / "CAPI.dll";
    CtoNETAPI* api = nullptr;
    DWORD answer = 0;

    hr = runtimeHost->ExecuteInDefaultAppDomain(
        assembly.c_str(),
        L"CtoNET.CAPI",
        L"InitForDotNETFramework",
        std::to_wstring((intptr_t)&api).c_str(),
        &answer);

    return SUCCEEDED(hr) ? api : nullptr;
}

#else
#include <iostream>

CtoNETAPI* LoadDotNETFrameworkAndBridgeAssembly()
{
    std::cerr << "The .NET Framework only exists on Windows." << std::endl;
    return nullptr;
}
#endif
