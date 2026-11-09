/* Java powerset view ownership and invalidation regressions.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
   Distributed under the GNU Affero General Public License, version 3 only. */
import parma_polyhedra_library.*;
import java.lang.ref.WeakReference;
import java.lang.reflect.*;

public class Powerset_Lifetime_test1 {
    static { System.loadLibrary("ppl_java"); }
    static void check(String message, boolean ok) {
        if (!ok) throw new AssertionError(message);
    }
    static Class<?> boxed(Class<?> t) { return t == long.class ? Long.class : t; }
    static boolean accepts(Class<?>[] types, Object[] args) {
        if (types.length != args.length) return false;
        for (int i=0; i<types.length; ++i)
            if (!boxed(types[i]).isInstance(args[i])) return false;
        return true;
    }
    static RuntimeException failure(ReflectiveOperationException e) {
        Throwable cause = e instanceof InvocationTargetException ? e.getCause() : e;
        if (cause instanceof RuntimeException) return (RuntimeException)cause;
        if (cause instanceof Error) throw (Error)cause;
        return new RuntimeException(cause);
    }
    static Object call(Object object, String name, Object... args) {
        try {
            for (Method m : object.getClass().getMethods())
                if (m.getName().equals(name) && accepts(m.getParameterTypes(),args))
                    return m.invoke(object,args);
            throw new AssertionError("missing method " + object.getClass() + "." + name);
        } catch (ReflectiveOperationException e) { throw failure(e); }
    }
    static Object make(Class<?> type, Object... args) {
        try {
            for (Constructor<?> c : type.getConstructors())
                if (accepts(c.getParameterTypes(),args)) return c.newInstance(args);
            throw new AssertionError("missing constructor " + type);
        } catch (ReflectiveOperationException e) { throw failure(e); }
    }
    static Object powerset(Class<?> type) { return make(type,1L,Degenerate_Element.UNIVERSE); }
    static void free(Object... objects) { for (Object o:objects) call(o,"free"); }
    static void invalid(String text, Runnable operation) {
        try { operation.run(); throw new AssertionError("accepted " + text); }
        catch (Invalid_Argument_Exception expected) {
            check("unexpected error for " + text, expected.getMessage().contains(text));
        }
    }
    static Constraint row() {
        return new Constraint(new Linear_Expression_Variable(new Variable(0)),
            Relation_Symbol.EQUAL, new Linear_Expression_Coefficient(new Coefficient(1)));
    }
    static void gc() { System.gc(); System.runFinalization(); System.gc(); }
    static void collected(WeakReference<?> weak) {
        for(int n=0;n<40 && weak.get()!=null;++n) {
            gc();
            try { Thread.sleep(10); } catch(InterruptedException e) { throw new RuntimeException(e); }
        }
        check("wrapper retained after last use",weak.get()==null);
    }
    static final class Detached {
        Object view;
        WeakReference<Object> owner, parent;
    }
    static Detached detached(Class<?> type, int mode) {
        Object owner=powerset(type), cursor=call(owner,"begin_iterator");
        Detached d=new Detached(); d.owner=new WeakReference<Object>(owner);
        d.parent=new WeakReference<Object>(cursor);
        d.view=mode==0 ? cursor : mode==1 ? call(owner,"end_iterator")
            : mode==2 ? make(cursor.getClass(),cursor) : call(cursor,"get_disjunct");
        return d;
    }
    static void retention(Class<?> type, int mode) {
        Detached d=detached(type,mode); gc();
        check("powerset collected while a view survives",d.owner.get()!=null);
        if(mode>=2) collected(d.parent);
        if(mode==3) check("retained disjunct unusable",call(d.view,"space_dimension").equals(1L));
        else { Object copy=make(d.view.getClass(),d.view); check("retained cursor unusable",(Boolean)call(copy,"equals",d.view)); free(copy); }
        free(d.view); d.view=null; collected(d.owner);
    }
    /** @verifies PPL-SPEC-001691 Checks retained owners, cursor boundaries and generations. */
    static void iterators(Class<?> type) {
        for(int mode=0;mode<3;++mode) retention(type,mode);
        Object p=powerset(type), q=powerset(type);
        Object first=call(p,"begin_iterator"), end=call(p,"end_iterator"), foreign=call(q,"begin_iterator");
        invalid("boundary",()->call(first,"prev"));
        invalid("boundary",()->call(end,"next"));
        invalid("different powersets",()->call(first,"equals",foreign));
        invalid("another powerset",()->call(p,"drop_disjunct",foreign));
        invalid("range",()->call(p,"drop_disjuncts",end,first));
        invalid("end iterator",()->call(p,"drop_disjunct",end));
        check("rejected operations changed cursor",(Boolean)call(first,"equals",call(p,"begin_iterator")));
        Object copy=make(first.getClass(),first);
        check("drop must return the same cursor",call(p,"drop_disjunct",first)==first);
        check("drop cursor must advance",(Boolean)call(first,"equals",call(p,"end_iterator")));
        invalid("no longer valid",()->call(copy,"next"));
        invalid("no longer valid",()->call(end,"next"));
        free(copy,copy,end,first,foreign,p,q);
        final Object a=powerset(type),b=powerset(type);
        Object i=call(a,"begin_iterator"), j=call(b,"begin_iterator");
        call(a,"swap",b);
        invalid("no longer valid",()->call(i,"next"));
        invalid("no longer valid",()->call(j,"next"));
        free(i,j);
        Object query=call(a,"begin_iterator"); call(a,"is_empty");
        invalid("no longer valid",()->call(query,"next")); free(query);
        Object stable=call(a,"begin_iterator");
        call(a,"space_dimension");call(a,"size");call(a,"OK");call(a,"ascii_dump");
        call(stable,"next");free(stable);
        Object text=call(a,"begin_iterator"); call(a,"toString");
        invalid("no longer valid",()->call(text,"next"));free(text);
        Object lo=call(a,"begin_iterator"), hi=call(a,"end_iterator");
        call(a,"drop_disjuncts",lo,lo);
        invalid("no longer valid",()->call(lo,"next"));
        invalid("no longer valid",()->call(hi,"prev"));free(lo,hi);
        Object mutation=call(a,"begin_iterator");call(a,"refine_with_constraint",row());
        invalid("no longer valid",()->call(mutation,"next"));free(mutation);
        Object released=call(a,"begin_iterator");free(a,a);
        invalid("no longer valid",()->call(released,"next"));free(released,released,b);
    }
    /** @verifies PPL-SPEC-001691 Checks read-only borrowed views and independent copies. */
    static void disjuncts(Class<?> type) {
        retention(type,3);
        Object p=powerset(type), i=call(p,"begin_iterator"), view=call(i,"get_disjunct");
        free(i); check("view incorrectly retained cursor rather than owner",call(view,"space_dimension").equals(1L));
        invalid("read-only",()->call(view,"refine_with_constraint",row()));
        Object copy=make(view.getClass(),view);call(copy,"refine_with_constraint",row());
        Object end=call(p,"end_iterator");invalid("end iterator",()->call(end,"get_disjunct"));free(end);
        call(p,"add_disjunct",view); // Aliased input must be read before invalidation.
        invalid("no longer valid",()->call(view,"space_dimension"));
        free(view,view);check("owned copy invalidated with borrowed input",call(copy,"space_dimension").equals(1L));
        final Object callbackOwner=powerset(type);
        Object callbackCursor=call(callbackOwner,"begin_iterator");
        Object callbackView=call(callbackCursor,"get_disjunct");
        Constraint_System callback=new Constraint_System() {
            public java.util.Iterator<Constraint> iterator() {
                free(callbackOwner); return super.iterator();
            }
        };
        callback.add(row());
        invalid("no longer valid",()->call(callbackView,"refine_with_constraints",callback));
        free(callbackCursor,callbackView,callbackOwner);

        Object fresh=call(p,"begin_iterator"), borrowed=call(fresh,"get_disjunct");free(p);
        invalid("no longer valid",()->call(borrowed,"space_dimension"));free(fresh,borrowed,copy);
    }
    public static void main(String[] args) throws Exception {
        Parma_Polyhedra_Library.initialize_library();
        for(String suffix:new String[]{"C_Polyhedron","NNC_Polyhedron","Grid"}) {
            Class<?> type;
            try { type=Class.forName("parma_polyhedra_library.Pointset_Powerset_"+suffix); }
            catch(ClassNotFoundException absent) { continue; }
            iterators(type);
            try { type.getMethod("begin_iterator").getReturnType().getMethod("get_disjunct"); }
            catch(NoSuchMethodException no_companion) { continue; }
            disjuncts(type);
        }
        gc(); Parma_Polyhedra_Library.finalize_library();
    }
}
