# C to .NET interoperability library

This project provides a dynamic library with a plain C interface to call .NET libraries.
The aim is to allow high level access to .NET libraries from other programming languages
and to be able to create instances of C# objects and invoke methods on them through FFI
bindings. It works with .NET Core and, on Windows, also with the legacy .NET Framework 4.8.

The code consists of a thin C interface, and a set of C# libraries that do most of the
work, by marshalling/unmarshalling params, loading assemblies, finding types, creating
instances and invoking methods. Things are structured like this:

- `C/CtoNET`: the C API we provide. It starts .NET, loads CAPI, and forwards each call to it.
- `CLR/CAPI`: the C# side of the C API. It converts arguments and results between C and .NET,
  and keeps handles to the objects that C is using.
- `CLR/Reflection`: finds types, creates instances and invokes methods.
- `CLR/TestLib`: a small library used by the tests.
- `Cuis`: a Cuis Smalltalk package that calls the C API, with its tests.

## Using a release

You need [.NET 8 or newer](https://dotnet.microsoft.com/download) or, on Windows, the .NET Framework 4.8. Each
[release](https://github.com/Cuis-Smalltalk/CDotNet/releases) has a zip for `windows-x64`, and a tar.gz for
`linux-x64`, `macos-arm64` (Apple silicon) and `macos-x64` (Intel), with:

- `ctonet.dll`, `libctonet.so` or `libctonet.dylib`: the C library.
- `CtoNET-CLR`: the C# DLLs that it loads. On Windows, `net48` has the ones for the .NET Framework.
- `DotNet`: the C header and the Cuis package.

Extract it in the directory your program runs from, because the library looks for `CtoNET-CLR` in the
current directory. For Cuis, that is `Cuis-Smalltalk-Dev`. If you downloaded it with a browser on a
Mac, then run this there, or macOS may block the library:

```
xattr -dr com.apple.quarantine libctonet.dylib CtoNET-CLR
```

Then, in Cuis:

```smalltalk
Feature require: 'DotNet'.
CtoNET startUpCore.
list := DotNETObject on: (DotNETHandle typeNamed: 'System.Collections.ArrayList') construct.
list Add: 42.
list get_Count
```

To use the .NET Framework instead, start with `CtoNET startUpFramework`.

To make a release, push a tag that starts with `v`, such as `v0.1`. CI builds and tests each platform,
and publishes the packages.

## Building

```
dotnet build CLR/CDotNET.sln
cmake -S C/CtoNET -B build && cmake --build build
```

The library looks for the C# DLLs in a `CtoNET-CLR` folder inside the current directory. To run
the C test, link it to the C# build:

```
ln -s ../CLR/build/Debug/net9.0 build/CtoNET-CLR
ctest --test-dir build --output-on-failure
```
