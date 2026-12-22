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
		if (Started())
		{
			std::cout << "[C] .NET already initialized." << std::endl;
			return false;
		}

		api = LoadDotNETFrameworkAndBridgeAssembly();
		return Started();
	}

	CTONET_LINKAGE bool CDECL InitHostingDotNETCore()
	{
		if (Started())
		{
			std::cout << "[C] .NET already initialized." << std::endl;
			return false;
		}

		api = LoadDotNETCoreAndBridgeAssembly();
		return Started();
	}

	CTONET_LINKAGE bool CDECL Started()
	{
		return api != nullptr;
	}

	CTONET_LINKAGE void CDECL SetLogging(int detail)
	{
		api->SetLogging(detail);
	}

	CTONET_LINKAGE char16_t* CDECL ObjectToString(InteropData *object)
	{
		return api->ObjectToString(object);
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

	CTONET_LINKAGE void CDECL Construct(InteropHandle type, long argCount, InteropData *args, InteropData *result)
	{
		api->Construct(type, argCount, args, result);
	}

	CTONET_LINKAGE void CDECL Send(const char16_t *selector, InteropHandle receiver, long argCount, InteropData *args, InteropData *result)
	{
		api->Send(selector, receiver, argCount, args, result);
	}

	CTONET_LINKAGE void CDECL SendCasting(const char16_t *selector, InteropHandle type, InteropHandle receiver, int argCount, InteropData *args, InteropData *result)
	{
		api->SendCasting(selector, type, receiver, argCount, args, result);
	}

	CTONET_LINKAGE void CDECL SendStatic(const char16_t *selector, InteropHandle type, int argCount, InteropData *args, InteropData *result)
	{
		api->SendStatic(selector, type, argCount, args, result);
	}

}   // "C"
