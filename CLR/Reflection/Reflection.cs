using System.Reflection;

namespace CtoNET
{
    public class ExceptionWrapper
    {
        private Exception exception;

        public ExceptionWrapper(Exception e)
        {
            exception = e;
        }

        public void LogException()
        {
            Console.WriteLine($"Exception: {exception.Message}");
        }

        public override string ToString()
        {
            return "ExceptionWrapper on: " + exception.ToString();
        }
    }

    public class Reflection
    {
        public Int32 logging = 0;

        public void SetLogging(Int32 level)
        {
            logging = level;
        }

        private void LogSend(string s)
        {
            if (logging > 0)
                Console.WriteLine(s);
        }

        public Type TypeNamed(string aName)
        {
            return Type.GetType(aName);
        }

        public object Construct(object type, object[] args)
        {
            try
            {
                Type aType = (Type)(type);
                Type[] types = Type.GetTypeArray(args);
                ConstructorInfo constructor = aType.GetConstructor(types);

                if (constructor == null)
                {
                    Exception exp = new System.IO.InvalidDataException("No matching constructor found");
                    return new ExceptionWrapper(exp);
                }

                LogSend($"constructing instance with {constructor}, {args.Length} args");
                return constructor.Invoke(args);
            }
            catch (Exception e)
            {
                ExceptionWrapper ew = new ExceptionWrapper(e);
                ew.LogException();
                return ew;
            }
        }
    }
}
