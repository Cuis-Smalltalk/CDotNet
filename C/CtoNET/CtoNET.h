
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

	// InteropData is the struct used to pass arguments and retvals forth and
	// from/to C/.net worlds.
	// Field sizes are mostly platform independent to avoid unnecesary problems, specially
	// with respect to 32 and 64 bits.
	// There is an analogue to this struct in the .net side, which is used to
    // marshal data to and from the C side. The .net struct is defined in
	// InteropBridge/InteropData.cs
#pragma pack(push, 4)
	typedef struct InteropData {
		uint32_t dataType;    // 0
		uint32_t arrayType;   // 1
		uint64_t arraySize;   // 8
		union {          // 12
			double quad;
			int32_t int32;
			uint32_t uint32;
			int64_t int64;
			uint64_t uint64;
			void* ptr;
			InteropHandle handle;
		};
	} InteropData;  // size 24
#pragma pack(pop)
	static_assert(sizeof(InteropData) == 24, "Unexpected InteropData size");

	CTONET_LINKAGE bool CDECL InitHostingDotNETFramework();
	CTONET_LINKAGE bool CDECL InitHostingDotNETCore();

	CTONET_LINKAGE void CDECL SetLogging(int detail);


	CTONET_LINKAGE InteropHandle CDECL TypeNamed(const char16_t* name);

	/**
	 *  Frees a handle to a .net object, so that the .net runtime can release the object when appropiate
	 */
	CTONET_LINKAGE void CDECL FreeGCHandle(InteropHandle handle);

	CTONET_LINKAGE void CDECL FreeHGlobal(void* data);

	/**
	 * Returns the result of toString applied to the passed object. Memory must be freed using FreeHGlobal 
	**/
	CTONET_LINKAGE const char16_t* CDECL ObjectName(InteropHandle hObject);

	/**
	 *  Loads by assembly partial name, using the GAC or probing paths (using Assembly.LoadWithPartialName). All deps
	 *  are also loaded. Can silently fail returning null. Also returns null if no dll is found. 
	 *  Otherwise, returns a handle to either assembly or, on some failures, an exception wrapper.
	**/
	CTONET_LINKAGE InteropHandle CDECL LoadAssembly(const char16_t* name);

	/**
	 *  Loads by assembly full name, using the GAC or probing paths (using Assembly.Load). All deps are also loaded.
	 *  Returns null if no dll is found, otherwise a handle to either assembly or, on failure, an exception wrapper
	**/
	CTONET_LINKAGE InteropHandle CDECL LoadAssemblyFullName(const char16_t* name);
	
	/**
	 *  Loads by assembly file path, (must be absolute, as it uses Assembly.LoadFrom). During caching, it manually
	 *  loads deps, of the loaded assembly, one by one.
	 *  Returns null if no dll is found, otherwise a handle to either assembly or, on failure, an exception wrapper
	**/
	CTONET_LINKAGE InteropHandle CDECL LoadAssemblyFile(const char16_t* name);

	/**
	 * Returns (in result arg) an array of all of our loaded assemblies
	*/
	CTONET_LINKAGE void CDECL LoadedAssemblies(InteropData *result);


	CTONET_LINKAGE void CDECL InvokeConstructor(InteropHandle type, long argCount, InteropData *args, InteropData *result);
	CTONET_LINKAGE void CDECL InvokeSelector(const char16_t *selector, InteropHandle receiver, long argCount, InteropData *args, InteropData *result);
	CTONET_LINKAGE void CDECL InvokeSelectorCastType(const char16_t *selector, InteropHandle aType, InteropHandle aReceiver, int argCount, InteropData *args, InteropData *result);
	CTONET_LINKAGE void CDECL InvokeStaticSelector(InteropHandle aType, const char16_t *aSelector, int argCount, InteropData *args, InteropData* data);
	CTONET_LINKAGE InteropHandle CDECL CollectionOf(InteropHandle aType, int size);
	CTONET_LINKAGE InteropHandle CDECL EnumerationFromKey(InteropHandle aType, const char16_t* name);
	CTONET_LINKAGE InteropHandle CDECL EnumerationFromValue(InteropHandle aType, int value);
	
}   // "C"

#endif // ~ _CTONET_H_
