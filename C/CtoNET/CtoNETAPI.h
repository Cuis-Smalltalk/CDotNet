
#ifndef _CTONETAPI_H_
#define _CTONETAPI_H_

#include "CtoNET.h"

typedef struct CtoNETAPI {
    void (*SetLogging)(int detail);
    InteropHandle (*LoadAssembly)(char16_t* name);
    InteropHandle (*LoadAssemblyFullName)(char16_t* name);
    InteropHandle (*LoadAssemblyFile)(char16_t* name);
    void (*LoadedAssemblies)(InteropData *result);
    InteropHandle (*TypeNamed)(char16_t* name);
    void (*FreeGCHandle)(InteropHandle handle);
    void (*FreeHGlobal)(void* data);
    char16_t* (*ObjectName)(InteropHandle hObject);

    void (*InvokeConstructor)(
        InteropHandle type,
        long argCount, InteropData *args, InteropData *result);
    void (*InvokeSelector)(
        const char16_t *selector,
         InteropHandle receiver,
         long argCount, InteropData *args, InteropData *result);
    void (*InvokeSelectorCastType)(
        const char16_t *selector,
        InteropHandle aType,
        InteropHandle aReceiver,
         int argCount, InteropData *args, InteropData *result);
    void (*InvokeStaticSelector)(
        InteropHandle aType,
        const char16_t *aSelector,
        int argCount, InteropData *args, InteropData* data);
    InteropHandle (*CollectionOf)(InteropHandle aType, int size);
    InteropHandle (*EnumerationFromKey)(InteropHandle aType, char16_t* name);
    InteropHandle (*EnumerationFromValue)(InteropHandle aType, int value);
} CtoNETAPI;

#endif // ~ _CTONETAPI_H_
