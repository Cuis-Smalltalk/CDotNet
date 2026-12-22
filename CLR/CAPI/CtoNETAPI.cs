using System.Runtime.InteropServices;

namespace CtoNET
{

    [StructLayout(LayoutKind.Sequential)]
    public struct CtoNETAPI
    {
        public IntPtr SetLogging;
        public IntPtr ObjectToString;
        public IntPtr FreeGCHandle;
        public IntPtr FreeHGlobal;
        public IntPtr TypeNamed;
        public IntPtr Construct;
        public IntPtr Send;
        public IntPtr SendStatic;
        public IntPtr SendCasting;
    }

}
