using System.Runtime.InteropServices;

namespace CtoNET
{
    public delegate IntPtr InitDelegate();
    public delegate void SetLoggingDelegate(int detail);
    public delegate void FreeGCHandleDelegate(IntPtr handle);
    public delegate void FreeHGlobalDelegate(IntPtr data);
    public delegate IntPtr TypeNamedDelegate(IntPtr name);

    public static class CAPI
    {
        private static CtoNETAPI api;

        private static SetLoggingDelegate setLoggingDelegate = new SetLoggingDelegate(SetLogging);
        private static FreeGCHandleDelegate freeGCHandleDelegate = new FreeGCHandleDelegate(FreeGCHandle);
        private static FreeHGlobalDelegate freeHGlobalDelegate = new FreeHGlobalDelegate(FreeHGlobal);
        private static TypeNamedDelegate typeNamedDelegate = new TypeNamedDelegate(TypeNamed);

        private static Reflection reflection = new Reflection();

        public static IntPtr InitForDotNETCore()
        {
            api.SetLogging = Marshal.GetFunctionPointerForDelegate(setLoggingDelegate);
            api.FreeGCHandle = Marshal.GetFunctionPointerForDelegate(freeGCHandleDelegate);
            api.FreeHGlobal = Marshal.GetFunctionPointerForDelegate(freeHGlobalDelegate);
            api.TypeNamed = Marshal.GetFunctionPointerForDelegate(typeNamedDelegate);

            IntPtr ptr = Marshal.AllocHGlobal(Marshal.SizeOf<CtoNETAPI>());
            Marshal.StructureToPtr(api, ptr, false);
            return ptr;
        }

        public static void SetLogging(Int32 detail)
        {
            reflection.SetLogging(detail);
        }

        public static IntPtr TypeNamed(IntPtr name)
        {
            String tname = Marshal.PtrToStringUni(name);
            Type type = reflection.TypeNamed(tname);
            return createHandle(type);
        }

        public static void FreeGCHandle(IntPtr pointer)
        {
            GCHandle gch = GCHandle.FromIntPtr(pointer);
            gch.Free();
        }

        public static void FreeHGlobal(IntPtr data)
        {
            Marshal.FreeHGlobal(data);
        }

        private static IntPtr createHandle(Object obj)
        {
            if (obj == null)
                return (IntPtr)0;
            return GCHandle.ToIntPtr(GCHandle.Alloc(obj));
        }

        public static Array convertPtrToArray(Int64 size, IntPtr data)
        {
            Array answer = Array.CreateInstance(typeof(Object), size);
            int structSize = Marshal.SizeOf(typeof(InteropData));
            for (int i = 0; i < size; i++)
            {
                IntPtr elemPtr = IntPtr.Add(data, i * structSize);
                InteropData elem = (InteropData)Marshal.PtrToStructure(elemPtr, typeof(InteropData));
                answer.SetValue(elem.asObject(), i);
            }

            return answer;
        }
    }
}
