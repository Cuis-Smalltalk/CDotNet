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

        public object InvokeMethod(object methodObj, object receiver, object[] args)
        {
            try
            {
                MethodInfo method = (MethodInfo)methodObj;
                LogSend($"invoking method with {method}, {args.Length} args");
                return method.Invoke(receiver, args);
            }
            catch (Exception e)
            {
                ExceptionWrapper ew = new ExceptionWrapper(e);
                ew.LogException();
                return ew;
            }
        }

        public object Send(string selector, object receiver, object[] args)
        {
            return SendTyped(selector, receiver?.GetType(), receiver, args);
        }

        public object SendTyped(string selector, Type aType, object receiver, object[] args)
        {
            try {
                MethodInfo method = LookupMethodForArguments(selector, aType, args);
                if (method == null)
                {
                    throw new MissingMethodException($"Method {selector} not found in {aType} with {args}");
                }

                return InvokeMethod(method, receiver, args);
            }
            catch (Exception e)
            {
                ExceptionWrapper ew = new ExceptionWrapper(e);
                ew.LogException();
                return ew;
            }
        }

        public object SendStatic(string selector, Type aType, object[] args)
        {
            return this.SendTyped(selector, aType, null, args);
        }

        private MethodInfo LookupMethodForArguments(string selector, Type receiverType, object[] args)
        {
            try
            {
                return receiverType.GetMethod(selector);
            }
            catch (System.Reflection.AmbiguousMatchException)
            {
                try
                {
                    return receiverType.GetMethod(selector, Type.GetTypeArray(args));
                }
                catch (ArgumentNullException)
                {
                }
            }

            MethodBase[] methods = this.methodsForSelector(receiverType, selector, args.Length);

            if (methods.Length > 0)
            {
                return LookupMethodForArguments(methods, receiverType, selector, args);
            }
            return null;
        }

        private MethodInfo LookupMethodForArguments(MethodBase[] methods, Type receiverType, string selector, object[] args)
        {
            foreach (MethodBase meth in methods)
            {
                MethodInfo method = receiverType.GetMethod(selector, this.GetMethodTypeArray(meth, args));
                if (method != null)
                    return method;
            }
            return null;
        }

        private Type[] GetMethodTypeArray(MethodBase m, object[] args)
        {
            Type[] argTypes = new Type[args.Length];

            for (int i = 0; i < args.Length; i++)
            {
                argTypes[i] = args[i] != null ? args[i].GetType() : m.GetParameters()[i].ParameterType;
            }

            return argTypes;
        }

        private MethodBase[] methodsForSelector(Type type, String selector, int numberOfArgs)
        {
            List<MethodBase> answer = new List<MethodBase>();
            MethodBase[] methods = type.GetMethods();
            foreach (MethodBase method in methods)
            {
                if (method.GetParameters().Length == numberOfArgs && method.Name.Equals(selector))
                    answer.Add(method);
            }
            return answer.ToArray();
        }
    }
}
