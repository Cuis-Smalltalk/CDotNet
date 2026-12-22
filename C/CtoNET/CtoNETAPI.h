
#ifndef _CTONETAPI_H_
#define _CTONETAPI_H_

#include "CtoNET.h"

typedef struct CtoNETAPI {
    void (*SetLogging)(int detail);
    char16_t* (*ObjectToString)(InteropData *object);
    void (*FreeGCHandle)(InteropHandle handle);
    void (*FreeHGlobal)(void* data);
    InteropHandle (*TypeNamed)(const char16_t* name);

    void (*Construct)(
        InteropHandle type,
        long argCount, InteropData *args, InteropData *result);
    void (*Send)(
        const char16_t *selector,
         InteropHandle receiver,
         long argCount, InteropData *args, InteropData *result);
    void (*SendStatic)(
        const char16_t *aSelector, 
        InteropHandle aType,
        int argCount, InteropData *args, InteropData* data);
   void (*SendCasting)(
        const char16_t *aSelector, 
        InteropHandle aType,
        InteropHandle receiver,
        int argCount, InteropData *args, InteropData* data);

} CtoNETAPI;

#endif // ~ _CTONETAPI_H_
