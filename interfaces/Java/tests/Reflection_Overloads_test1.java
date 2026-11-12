/* Reflection dispatch controls, requiring no native library.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
   Distributed under the GNU Affero General Public License, version 3 only. */
import java.lang.reflect.*;
import java.io.Serializable;

public class Reflection_Overloads_test1 {
    public static class Cursor {
        public boolean equals(Cursor other) { return other != null; }
    }
    public static class Copy {
        final String selected;
        public Copy(Object other) { selected = "object"; }
        public Copy(Cursor other) { selected = "cursor"; }
        public Copy(long value) { selected = "long"; }
    }
    public static class Ambiguous {
        public Ambiguous(CharSequence value) { }
        public Ambiguous(Serializable value) { }
        public void consume(CharSequence value) { }
        public void consume(Serializable value) { }
    }
    public static class Generic<T> {
        public T identity(T value) { return value; }
    }
    public static class Typed extends Generic<Cursor> {
        public Cursor identity(Cursor value) { return value; }
    }
    static final RuntimeException runtime = new IllegalArgumentException("native contract");
    static final Error error = new AssertionError("native assertion");
    public static class Throwing {
        public Throwing() { throw runtime; }
    }
    private static void check(boolean result) {
        if (!result) throw new AssertionError("reflection dispatch control failed");
    }
    private static void ambiguous(Runnable operation) {
        try { operation.run(); }
        catch (AssertionError expected) {
            check(expected.getMessage().contains("ambiguous"));
            return;
        }
        throw new AssertionError("ambiguous overload accepted");
    }
    public static void main(String[] args) throws Exception {
        Cursor original = new Cursor(), copy = new Cursor();
        Method broad = Object.class.getMethod("equals", Object.class);
        Method typed = Cursor.class.getMethod("equals", Cursor.class);
        // These two orders are both permitted by Class.getMethods(). A first
        // compatible match would fail the broad-first control.
        check(!(Boolean) broad.invoke(copy, original));
        check((Boolean) typed.invoke(copy, original));
        for (Method[] order : new Method[][] {{broad, typed}, {typed, broad}})
            check(PPL_Test_Reflection.method(order, "equals", original).equals(typed));
        check((Boolean) PPL_Test_Reflection.call(copy, "equals", original));
        Constructor<?> objectCopy = Copy.class.getConstructor(Object.class);
        Constructor<?> cursorCopy = Copy.class.getConstructor(Cursor.class);
        for (Constructor<?>[] order : new Constructor<?>[][] {
                {objectCopy, cursorCopy}, {cursorCopy, objectCopy}})
            check(PPL_Test_Reflection.constructor(order, original).equals(cursorCopy));
        check(((Copy) PPL_Test_Reflection.make(Copy.class, original)).selected.equals("cursor"));
        check(((Copy) PPL_Test_Reflection.make(Copy.class, 1L)).selected.equals("long"));
        ambiguous(() -> PPL_Test_Reflection.make(Ambiguous.class, "text"));
        ambiguous(() -> PPL_Test_Reflection.call(new Ambiguous((CharSequence) ""), "consume", "text"));
        check(PPL_Test_Reflection.call(new Typed(), "identity", original) == original);
        try { PPL_Test_Reflection.make(Throwing.class); throw new AssertionError("exception lost"); }
        catch (RuntimeException expected) { check(expected == runtime); }
        // Methods can be invoked without constructing a deliberately throwing class.
        try {
            PPL_Test_Reflection.call(new ThrowsMethods(), "runtime");
            throw new AssertionError("exception lost");
        } catch (RuntimeException expected) { check(expected == runtime); }
        try {
            PPL_Test_Reflection.call(new ThrowsMethods(), "error");
            throw new AssertionError("error lost");
        } catch (Error expected) { check(expected == error); }
        System.out.println("PASS: deterministic reflection overloads");
    }
    public static class ThrowsMethods {
        public void runtime() { throw runtime; }
        public void error() { throw error; }
    }
}
