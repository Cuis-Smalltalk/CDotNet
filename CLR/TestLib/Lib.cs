using System.Collections;

namespace CtoNET
{
    public class MySet
    {
        private ArrayList list;
        public MySet() {
            list = new ArrayList();
        }

        public void Add(object item) {
            if (!list.Contains(item)) list.Add(item);
        }

        public bool Contains(object item) {
            return list.Contains(item);
        }

        public object Count {
            get { return list.Count; }
        }
    }
}
