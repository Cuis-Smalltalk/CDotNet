
#ifndef _CTONETAPI_H_
#define _CTONETAPI_H_

#include "CtoNET.h"

typedef struct CtoNETAPI {
    void (*SetLogging)(int detail);
    InteropHandle (*LoadAssembly)(wchar_t* name);
    InteropHandle (*LoadAssemblyFullName)(wchar_t* name);
    InteropHandle (*LoadAssemblyFile)(wchar_t* name);
    void (*LoadedAssemblies)(InteropData *result);
    InteropHandle (*TypeNamed)(wchar_t* name);
    void (*FreeGCHandle)(InteropHandle handle);
    void (*FreeHGlobal)(void* data);
    wchar_t* (*ObjectName)(InteropHandle hObject);

    void (*InvokeConstructor)(
        InteropHandle type,
        long argCount, InteropData *args, InteropData *result);
    void (*InvokeSelector)(
        const wchar_t *selector,
         InteropHandle receiver,
         long argCount, InteropData *args, InteropData *result);
    void (*InvokeSelectorCastType)(
        const wchar_t *selector,
        InteropHandle aType,
        InteropHandle aReceiver,
         int argCount, InteropData *args, InteropData *result);
    void (*InvokeStaticSelector)(
        InteropHandle aType,
        const wchar_t *aSelector, 
        int argCount, InteropData *args, InteropData* data);
    InteropHandle (*CollectionOf)(InteropHandle aType, int size);
    InteropHandle (*EnumerationFromKey)(InteropHandle aType, wchar_t* name);
    InteropHandle (*EnumerationFromValue)(InteropHandle aType, int value);
} CtoNETAPI;

#endif // ~ _CTONETAPI_H_
