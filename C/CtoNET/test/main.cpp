#include "CtoNET.h"
#include <cstdio>
#include <cuchar>
#include <stdexcept>
#include <ctime>
#include <string>
#include <iostream>

void check(bool ok, const char *what)
{
    printf("%s: %s\n", ok ? "ok" : "FAILED", what);
    if (!ok)
        throw std::runtime_error(what);
}

void PrintObject(InteropData *object)
{
    char16_t* str = ObjectToString(object);
    std::u16string u16str(str);
    std::wstring wstr(u16str.begin(), u16str.end());
    std::wcout << L"[C] Object: " << wstr << std::endl;
    FreeHGlobal(str);
}

InteropHandle loadMyLibAssembly(bool framework)
{
    InteropHandle assemblyClass = TypeNamed(u"System.Reflection.Assembly");
    InteropData asmName, result;

    asmName.dataType = TypeCodes::String;
    asmName.wstr = framework ? u"CtoNET-CLR/net48/TestLib.dll" : u"CtoNET-CLR/TestLib.dll";
    SendStatic(u"LoadFrom", assemblyClass, 1, &asmName, &result);
    PrintObject(&result);
    return result.handle;
}

InteropHandle getMyLibSetType(InteropHandle assembly)
{
    InteropData typeName, result;

    typeName.dataType = TypeCodes::String;
    typeName.wstr = u"CtoNET.MySet";
    Send(u"GetType", assembly, 1, &typeName, &result);
    PrintObject(&result);
    return result.handle;
}

InteropHandle constructSet(InteropHandle setType)
{
    InteropData result;
    Construct(setType, 0, NULL, &result);
    return result.handle;
}

void useSet(InteropHandle set)
{
    InteropData result, arg;
    arg.dataType = TypeCodes::Int32;
    arg.int32 = 42;
    Send(u"Add", set, 1, &arg, &result);

    arg.dataType = TypeCodes::String;
    arg.wstr = u"Hello from C world!";
    Send(u"Add", set, 1, &arg, &result);


    Send(u"get_Count", set, 0, NULL, &result);
    check(result.dataType == TypeCodes::Int32 && result.int32 == 2, "Count is 2");

    arg.dataType = TypeCodes::Int32;
    arg.int32 = 42;
    Send(u"Contains", set, 1, &arg, &result);
    check(result.dataType == TypeCodes::Boolean && result.int32 == 1, "Contains 42");
}

void init(bool framework)
{
    check(!Started(), "not started yet");
    if (framework)
        check(InitHostingDotNETFramework(), "InitHostingDotNETFramework");
    else
        check(InitHostingDotNETCore(), "InitHostingDotNETCore");
    check(Started(), "started");
}

void testSet(bool framework)
{
    init(framework);

    InteropHandle asmHandle = loadMyLibAssembly(framework);
    InteropHandle setType   = getMyLibSetType(asmHandle);
    InteropHandle set       = constructSet(setType);

    useSet(set);

    clock_t start = clock();
    for (int i = 0; i < 100000; i++)
    {
        InteropData result, arg;
        arg.dataType = TypeCodes::Int32;
        arg.int32 = 42 + i;
        Send(u"Add", set, 1, &arg, &result);
    }
    clock_t end = clock();
    double elapsed_secs = double(end - start) / CLOCKS_PER_SEC;
    printf("Added 100000 items in %f seconds\n", elapsed_secs);
}


int main(int argc, char **argv)
{
    try
    {
        testSet(argc > 1 && std::string(argv[1]) == "framework");
    }
    catch (const std::exception &e)
    {
        return 1;
    }
    return 0;
}
