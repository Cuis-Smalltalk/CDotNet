using System.Runtime.InteropServices;

namespace Interop
{

    [StructLayout(LayoutKind.Sequential)]
    public struct CtoNETAPI
    {
        public IntPtr SetLogging;
    }

}