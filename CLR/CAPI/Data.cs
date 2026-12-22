using System.Runtime.InteropServices;

namespace CtoNET
{
    [StructLayout(LayoutKind.Explicit)]
    public struct InteropData
    {
        [FieldOffset(0)]
        public int dataType;
        [FieldOffset(4)]
        public int arrayType;
        [FieldOffset(8)]
        public Int64 arraySize;
        [FieldOffset(16)]
        public double quad;
        [FieldOffset(16)]
        public Int32 int32;
        [FieldOffset(16)]
        public UInt32 uint32;
        [FieldOffset(16)]
        public Int64 int64;
        [FieldOffset(16)]
        public UInt64 uint64;
        [FieldOffset(16)]
        public IntPtr ptr;

        public InteropData(object obj)
        {
            this = default;
            if (obj == null)
                return;

            GCHandle gch;
            TypeCode typeCode = Type.GetTypeCode(obj.GetType());
            this.dataType = (int)typeCode;

            switch (typeCode)
            {
                case TypeCode.Empty:
                    break;
                case TypeCode.DBNull:
                    break;
                case TypeCode.Boolean:
                    if ((bool)obj)
                        this.int32 = 1;
                    else this.int32 = 0;
                    break;
                case TypeCode.SByte:
                case TypeCode.Byte:
                    this.arraySize = 1;
                    this.int32 = Convert.ToInt32(obj);
                    break;
                case TypeCode.Char:
                    this.arraySize = 2;
                    this.int32 = System.Convert.ToInt32((Char)obj);
                    break;
                case TypeCode.Single:
                    typeCode = TypeCode.Double;
                    this.dataType = System.Convert.ToUInt16(typeCode);
                    this.quad = System.Convert.ToDouble(obj);
                    break;
                case TypeCode.Double:
                    this.quad = (double)(obj);
                    break;
                case TypeCode.Decimal:
                    typeCode = TypeCode.Double;
                    this.dataType = System.Convert.ToUInt16(typeCode);
                    this.quad = Convert.ToDouble(obj);
                    break;
                case TypeCode.Int16:
                case TypeCode.Int32:
                    this.int32 = Convert.ToInt32(obj);
                    break;
                case TypeCode.UInt16:
                case TypeCode.UInt32:
                    this.uint32 = Convert.ToUInt32(obj);
                    break;
                case TypeCode.Int64:
                    this.int64 = (Int64)(obj);
                    break;
                case TypeCode.UInt64:
                    this.uint64 = (UInt64)(obj);
                    break;
                case TypeCode.String:
                    this.arraySize = 4;
                    this.ptr = Marshal.StringToHGlobalUni((string)(obj));
                    break;
                case TypeCode.Object:
                    this.arraySize = 4;
                    if (typeof(IntPtr).IsInstanceOfType(obj))
                    {   // return IntPtr's as 64-bit ints
                        this.dataType = (int)TypeCode.Int64;
                        this.int64 = (Int64)((IntPtr)obj);
                        break;
                    }
                    if (typeof(ExceptionWrapper).IsInstanceOfType(obj))
                        dataType = 27;
                    gch = GCHandle.Alloc(obj);
                    this.ptr = GCHandle.ToIntPtr(gch);
                    break;

                default:    // not handled....
                    this.arraySize = 4;
                    gch = GCHandle.Alloc(obj);
                    this.ptr = GCHandle.ToIntPtr(gch);
                    break;
            }
        }
    }
}
