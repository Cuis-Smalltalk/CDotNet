
using System.Runtime.InteropServices;

namespace Interop
{
    public delegate IntPtr InitDelegate();
    delegate void SetLoggingDelegate(int detail);

    public struct LibArgs
    {
        public IntPtr Message;
    }

    public static class Bridge
    {
        private static CtoNETAPI api;

        private static SetLoggingDelegate setLoggingDelegate = new SetLoggingDelegate(SetLogging);

        //private static Interop.Reflection reflection = new Interop.Reflection();

        public static IntPtr InitForDotNETCore()
        {

            api.SetLogging = Marshal.GetFunctionPointerForDelegate(setLoggingDelegate);

            IntPtr ptr = Marshal.AllocHGlobal(Marshal.SizeOf<CtoNETAPI>());
            Marshal.StructureToPtr(api, ptr, false);
            return ptr;
        }


        public static void SetLogging(Int32 detail)
        {
            Console.WriteLine($"Interop.Bridge Started loging!");
            //reflection.SetLogging(detail);
        }


    }       // class
}           // namespace
