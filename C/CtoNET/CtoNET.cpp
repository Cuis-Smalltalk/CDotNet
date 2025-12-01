#include <cstdlib>
#include <iostream>

#define BUILDING
#include "CtoNET.h"
#include "CtoNETAPI.h"

CtoNETAPI* LoadDotNETFrameworkAndBridgeAssembly();
CtoNETAPI* LoadDotNETCoreAndBridgeAssembly();

static CtoNETAPI *api = nullptr;

extern "C"
{

	CTONET_LINKAGE bool CDECL InitHostingDotNETFramework()
	{
		if (api != nullptr)
		{
			std::cout << "[C] .NET already initialized." << std::endl;
			return false;
		}

		api = LoadDotNETFrameworkAndBridgeAssembly();
		return api != nullptr;
	}

	CTONET_LINKAGE bool CDECL InitHostingDotNETCore()
	{
		if (api != nullptr)
		{
			std::cout << "[C] .NET already initialized." << std::endl;
			return false;
		}

		api = LoadDotNETCoreAndBridgeAssembly();
		return api != nullptr;
	}

	CTONET_LINKAGE void CDECL SetLogging(int detail)
	{
		api->SetLogging(detail);
	}

	CTONET_LINKAGE InteropHandle CDECL TypeNamed(const char16_t *name)
	{
		return api->TypeNamed(name);
	}

	CTONET_LINKAGE void CDECL FreeGCHandle(InteropHandle handle)
	{
		api->FreeGCHandle(handle);
	}

	CTONET_LINKAGE void CDECL FreeHGlobal(void* data)
	{
		api->FreeHGlobal(data);
	}

	CTONET_LINKAGE const char16_t* CDECL ObjectName(InteropHandle hObject)
	{
		return ((const char16_t*)(void*)api->ObjectName(hObject));
	}

	CTONET_LINKAGE InteropHandle CDECL LoadAssembly(const char16_t *name)
	{
		std::cout << "[C] Loading assembly: " << name << std::endl;
		return  api->LoadAssembly(name);
	}

	CTONET_LINKAGE InteropHandle CDECL LoadAssemblyFullName(const char16_t *name)
	{
		return api->LoadAssemblyFullName(name);
	}

	CTONET_LINKAGE InteropHandle CDECL LoadAssemblyFile(const char16_t *name)
	{
		return api->LoadAssemblyFile(name);
	}


	CTONET_LINKAGE void CDECL LoadedAssemblies(InteropData *result)
	{
		api->LoadedAssemblies(result);
	}

	CTONET_LINKAGE void CDECL InvokeConstructor(InteropHandle type, long argCount, InteropData *args, InteropData *result)
	{
		api->InvokeConstructor(type, argCount, args, result);
	}

	CTONET_LINKAGE void CDECL InvokeSelector(const char16_t *selector, InteropHandle receiver, long argCount, InteropData *args, InteropData *result)
	{
		api->InvokeSelector(selector, receiver, argCount, args, result);
	}

	CTONET_LINKAGE void CDECL InvokeSelectorCastType(const char16_t *selector, InteropHandle aType, InteropHandle aReceiver, int argCount, InteropData *args, InteropData *result)
	{
		api->InvokeSelectorCastType(selector, aType, aReceiver, argCount, args, result);
	}

	CTONET_LINKAGE void CDECL InvokeStaticSelector(InteropHandle aType, const char16_t *aSelector, int argCount, InteropData *args, InteropData *result)
	{
		api->InvokeStaticSelector(aType, aSelector, argCount, args, result);
	}

	CTONET_LINKAGE InteropHandle CDECL CollectionOf(InteropHandle aType, int size)
	{
		return api->CollectionOf(aType, size);
	}

	CTONET_LINKAGE InteropHandle CDECL EnumerationFromKey(InteropHandle aType, const char16_t *name)
	{
		return api->EnumerationFromKey(aType, name);
	}

	CTONET_LINKAGE InteropHandle CDECL EnumerationFromValue(InteropHandle aType, int value)
	{
		return api->EnumerationFromValue(aType, value);
	}

}   // "C"
