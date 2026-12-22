# C to .NET interoperability library

This project provides a dynamic library with a plain C interface to call .NET libraries.
The aim is to allow high level access to .NET libraries from other programming languages
and to be able to create instances of C# objects and invoke methods on them through FFI
bindings. It works with .NET Core. A loader for the legacy .NET Framework is started, but not
finished.

The code consists of a thin C interface, and a set of C# libraries that do most of the
work, by marshalling/unmarshalling params, loading assemblies, finding types, creating
instances and invoking methods. Things are structured like this:

- `C/CtoNET`: the C API we provide. It starts .NET, loads CAPI, and forwards each call to it.
- `CLR/CAPI`: the C# side of the C API. It converts arguments and results between C and .NET,
  and keeps handles to the objects that C is using.
- `CLR/Reflection`: finds types, creates instances and invokes methods.
- `CLR/TestLib`: a small library used by the tests.
- `Cuis`: a Cuis Smalltalk package that calls the C API, with its tests.

## Building

```
dotnet build CLR/CDotNET.sln
cmake -S C/CtoNET -B build && cmake --build build
```

The library looks for the C# DLLs in a `CtoNET-CLR` folder inside the current directory. To run
the C test, link it to the C# build:

```
ln -s ../CLR/build/Debug/net9.0 build/CtoNET-CLR
cd build && ./ctonet_test
```
