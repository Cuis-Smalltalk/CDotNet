using System.Runtime.InteropServices;

namespace CtoNET
{
    public delegate IntPtr InitDelegate();
    public delegate void SetLoggingDelegate(int detail);
    public delegate IntPtr ObjectToStringDelegate(IntPtr ptrIn);
    public delegate void FreeGCHandleDelegate(IntPtr handle);
    public delegate void FreeHGlobalDelegate(IntPtr data);
    public delegate IntPtr TypeNamedDelegate(IntPtr name);
    public delegate void ConstructDelegate(IntPtr type, Int32 argCount, IntPtr args, IntPtr result);
    public delegate void SendDelegate(IntPtr aSelector, IntPtr aReceiver, Int32 argCount, IntPtr args, IntPtr result);
    public delegate void SendStaticDelegate(IntPtr aSelector, IntPtr aType, Int32 argCount, IntPtr args, IntPtr result);

    public static class CAPI
    {
        private static CtoNETAPI api;

        private static SetLoggingDelegate setLoggingDelegate = new SetLoggingDelegate(SetLogging);
        private static FreeGCHandleDelegate freeGCHandleDelegate = new FreeGCHandleDelegate(FreeGCHandle);
        private static FreeHGlobalDelegate freeHGlobalDelegate = new FreeHGlobalDelegate(FreeHGlobal);
        private static TypeNamedDelegate typeNamedDelegate = new TypeNamedDelegate(TypeNamed);
        private static ObjectToStringDelegate objectToStringDelegate = new ObjectToStringDelegate(ObjectToString);
        private static ConstructDelegate constructDelegate = new ConstructDelegate(Construct);
        private static SendDelegate sendDelegate = new SendDelegate(Send);
        private static SendStaticDelegate sendStaticDelegate = new SendStaticDelegate(SendStatic);

        private static Reflection reflection = new Reflection();

        public static IntPtr InitForDotNETCore()
        {
            api.SetLogging = Marshal.GetFunctionPointerForDelegate(setLoggingDelegate);
            api.FreeGCHandle = Marshal.GetFunctionPointerForDelegate(freeGCHandleDelegate);
            api.FreeHGlobal = Marshal.GetFunctionPointerForDelegate(freeHGlobalDelegate);
            api.TypeNamed = Marshal.GetFunctionPointerForDelegate(typeNamedDelegate);
            api.ObjectToString = Marshal.GetFunctionPointerForDelegate(objectToStringDelegate);
            api.Construct = Marshal.GetFunctionPointerForDelegate(constructDelegate);
            api.Send = Marshal.GetFunctionPointerForDelegate(sendDelegate);
            api.SendStatic = Marshal.GetFunctionPointerForDelegate(sendStaticDelegate);

            IntPtr ptr = Marshal.AllocHGlobal(Marshal.SizeOf<CtoNETAPI>());
            Marshal.StructureToPtr(api, ptr, false);
            return ptr;
        }

        // From C, the .NET Framework can only invoke methods that take a string and return an int,
        // so C passes the address where it wants the API pointer
        public static int InitForDotNETFramework(string address)
        {
            Marshal.WriteIntPtr((IntPtr)Int64.Parse(address), InitForDotNETCore());
            return 0;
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

        public static IntPtr ObjectToString(IntPtr ptrIn)
        {
            InteropData data = (InteropData)Marshal.PtrToStructure(ptrIn, typeof(InteropData));
            Object obj = data.asObject();
            if (obj == null)
            {
                return Marshal.StringToHGlobalUni("Object is null");
            }
            else
            {
                return Marshal.StringToHGlobalUni(obj.ToString());
            }
        }

        public static void Construct(IntPtr type, Int32 argCount, IntPtr args, IntPtr result)
        {
            Type dnType = (Type)restoreFromHandle(type);
            Array arguments = convertPtrToArray(argCount, args);
            Object answer = reflection.Construct(dnType, (object[])arguments);
            InteropData stid = new InteropData(answer);
            Marshal.StructureToPtr(stid, result, false);
        }

        public static void Send(IntPtr aSelector, IntPtr aReceiver, Int32 argCount, IntPtr args, IntPtr result)
        {
            String selector = Marshal.PtrToStringUni(aSelector);
            Object receiver = restoreFromHandle(aReceiver);
            Array arguments = convertPtrToArray(argCount, args);

            Object answer = reflection.Send(selector, receiver, (object[])arguments);

            InteropData data = new InteropData(answer);
            Marshal.StructureToPtr(data, result, false);
        }

        public static void SendStatic(IntPtr aSelector, IntPtr aType, Int32 argCount, IntPtr args, IntPtr result)
        {
            String selector = Marshal.PtrToStringUni(aSelector);
            Type type = (Type)restoreFromHandle(aType);
            Array arguments = convertPtrToArray(argCount, args);
            Object answer = reflection.SendStatic(selector, type, (object[])arguments);
            InteropData data = new InteropData(answer);
            Marshal.StructureToPtr(data, result, false);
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

        private static Object restoreFromHandle(IntPtr handle)
        {
            if (handle == (IntPtr)0)
                return null;
            return GCHandle.FromIntPtr(handle).Target;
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
