
#ifndef _CTONET_H_
#define _CTONET_H_

#include <cstdint>

#ifdef _WIN32
  #ifdef BUILDING
    #define CTONET_LINKAGE __declspec(dllexport)

  #else
    #define CTONET_LINKAGE __declspec(dllimport)

    #if defined(_MSC_VER)
      #if defined(_M_IX86)
        #pragma comment(lib, "CtoNETFramework-Win32.lib")
      #elif defined(_M_X64)
        #pragma comment(lib, "CtoNETFramework-x64.lib")
      #elif defined(_M_ARM64)
        #pragma comment(lib, "CtoNETFramework-arm64.lib")
      #else
       // unknown ISA, just link with build system
      #endif
    #endif
  #endif
#else
  #ifdef BUILDING
    #define CTONET_LINKAGE __attribute__((visibility("default")))
  #else
    #define CTONET_LINKAGE
  #endif
#endif



//#define CDECL __cdecl
#define CDECL __attribute__((cdecl))

extern "C"
{
	enum TypeCodes {
		Empty = 0,
		Object = 1,
		DBNull = 2,
		Boolean = 3,
		Char = 4,
		SByte = 5,
		Byte = 6,
		Int16 = 7,
		UInt16 = 8,
		Int32 = 9,
		UInt32 = 10,
		Int64 = 11,
		UInt64 = 12,
		Single = 13,
		Double = 14,
		Decimal = 15,
		DateTime = 16,
		String = 18,
		ExceptionWrapper = 27
	};

	typedef intptr_t InteropHandle;

/** 
 *  InteropData is the struct used to pass arguments and retvalues forth and back
 *  from/to C/.NET worlds.
 *  Field sizes are mostly platform independent to avoid unnecesary problems, 
 *  specially with respect to 32 and 64 bits.
 *  There is an analogue to this struct in the .NET side, which is used to
 *  marshal data to and from the C side. The .NET struct is defined in
 *  InteropCLR/InteropData.cs
**/
#pragma pack(push, 4)
	typedef struct InteropData {
		uint32_t dataType;    // 0
		uint32_t arrayType;   // 4
		uint64_t arraySize;   // 8
		union {          // 16
			double quad;
			int32_t int32;
			uint32_t uint32;
			int64_t int64;
			uint64_t uint64;
			const char16_t *wstr;
			void *ptr;
			InteropHandle handle;
		};
	} InteropData;  // size 24
#pragma pack(pop)
	static_assert(sizeof(InteropData) == 24, "Unexpected InteropData size");

	CTONET_LINKAGE bool CDECL InitHostingDotNETFramework();
	CTONET_LINKAGE bool CDECL InitHostingDotNETCore();

	CTONET_LINKAGE bool CDECL Started();

	CTONET_LINKAGE InteropHandle CDECL TypeNamed(const char16_t* name);

	CTONET_LINKAGE void CDECL Construct(InteropHandle type, long argCount, InteropData *args, InteropData *result);
	CTONET_LINKAGE void CDECL Send(const char16_t *selector, InteropHandle receiver, long argCount, InteropData *args, InteropData *result);
	CTONET_LINKAGE void CDECL SendCasting(const char16_t *selector, InteropHandle aType, InteropHandle aReceiver, int argCount, InteropData *args, InteropData *result);
	CTONET_LINKAGE void CDECL SendStatic(const char16_t *aSelector, InteropHandle aType, int argCount, InteropData *args, InteropData* data);

	/**
	 * Debugging/logging functions
	**/
	CTONET_LINKAGE void CDECL SetLogging(int detail);
	CTONET_LINKAGE char16_t* CDECL ObjectToString(InteropData *object);

	/**
	 *  Frees a handle to a .NET object, so that the .NET runtime can release the object when appropiate
	 */
	CTONET_LINKAGE void CDECL FreeGCHandle(InteropHandle handle);

	/**
	 * Frees memory allocated by the .NET side when returning strings or arrays.
	 */
	CTONET_LINKAGE void CDECL FreeHGlobal(void* data);

}   // "C"

#endif // ~ _CTONET_H_
