
// This file is part of the CtoNETFramework project.
// Here we implement the function to load the CLR using the .NET Framework
// hosting APIs.
// After the CLR is loaded, it loads the .NET bridge assembly, which provides
// a table of function pointers that can be used to call .NET methods from C code.

#include <iostream>
#include "CtoNETAPI.h"

#if !defined(DOTNET_FRAMEWORK_UNSUPPORTED) && defined(_WIN32) // the .NET Framework hosting APIs are only available on Windows
#include <windows.h>
#include <metahost.h>


typedef HRESULT (__stdcall *CLRCreateInstanceFn)(REFCLSID clsid, REFIID riid, LPVOID *ppInterface);
typedef CtoNETAPI* (__cdecl *InitFn)();

CtoNETAPI* LoadDotNETFrameworkAndBridgeAssembly()
{
    HMODULE mscoree = LoadLibraryW(L"mscoree.dll");
    if (!mscoree) return nullptr;

    auto pCLRCreateInstance = (CLRCreateInstanceFn)GetProcAddress(mscoree, "CLRCreateInstance");
    if (!pCLRCreateInstance) return nullptr;

    ICLRMetaHost* metaHost = nullptr;
    ICLRRuntimeInfo* runtimeInfo = nullptr;
    ICLRRuntimeHost* runtimeHost = nullptr;

    HRESULT hr = pCLRCreateInstance(CLSID_CLRMetaHost, IID_ICLRMetaHost, (void**)&metaHost);
    if (FAILED(hr)) return nullptr;

    hr = metaHost->GetRuntime(L"v4.0.30319", IID_ICLRRuntimeInfo, (void**)&runtimeInfo);
    if (FAILED(hr)) return nullptr;

    hr = runtimeInfo->BindToHost(nullptr);
    hr = runtimeInfo->GetInterface(CLSID_CorRuntimeHost, IID_ICLRRuntimeHost, (void**)&runtimeHost);
    if (FAILED(hr)) return nullptr;

    hr = runtimeHost->Start();
    if (FAILED(hr)) return nullptr;

    DWORD retVal = 0;
    wchar_t resultBuf[128] = {};

    hr = runtimeHost->ExecuteInDefaultAppDomain(
        L"InteropBridge.dll",
        L"Interop.CtoNETAPI",
        L"Init",
        L"",
        resultBuf,
        &retVal);

    if (FAILED(hr)) return nullptr;

    void* init_fn_ptr = (void*)(_wcstoui64(resultBuf, nullptr, 16));
    return ((InitFn)init_fn_ptr)();
}

#else
CtoNETAPI* LoadDotNETFrameworkAndBridgeAssembly()
{
    std::cerr << ".NET Framework support is disabled." << std::endl;
    return nullptr;
}
#endif
