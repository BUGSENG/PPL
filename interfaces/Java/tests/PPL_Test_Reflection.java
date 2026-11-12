/* Deterministic reflection for the Java lifetime fixtures.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
   Distributed under the GNU Affero General Public License, version 3 only. */
import java.lang.reflect.*;
import java.util.ArrayList;
import java.util.List;

final class PPL_Test_Reflection {
    private PPL_Test_Reflection() { }
    private static Class<?> boxed(Class<?> type) {
        return type == long.class ? Long.class : type;
    }
    private static boolean accepts(Class<?>[] types, Object[] args) {
        if (types.length != args.length) return false;
        for (int i = 0; i < types.length; ++i)
            if (!boxed(types[i]).isInstance(args[i])) return false;
        return true;
    }
    private static boolean atLeastAsSpecific(Class<?>[] left, Class<?>[] right) {
        for (int i = 0; i < left.length; ++i)
            if (!boxed(right[i]).isAssignableFrom(boxed(left[i]))) return false;
        return true;
    }
    // Reflection does not specify enumeration order. Require a unique candidate
    // whose parameter types dominate all other applicable candidates. In
    // particular, iterator.equals(Iterator) must beat Object.equals(Object).
    private static <T extends Executable> T select(List<T> candidates, Object[] args,
                                                  String description) {
        T selected = null;
        for (T candidate : candidates) {
            Class<?>[] types = candidate.getParameterTypes();
            if (!accepts(types, args)) continue;
            boolean best = true;
            for (T other : candidates)
                if (accepts(other.getParameterTypes(), args)
                    && !atLeastAsSpecific(types, other.getParameterTypes())) {
                    best = false;
                    break;
                }
            if (best) {
                if (selected != null)
                    throw new AssertionError("ambiguous " + description + ": "
                                             + selected + " / " + candidate);
                selected = candidate;
            }
        }
        if (selected == null)
            throw new AssertionError("missing or ambiguous " + description);
        return selected;
    }
    static Method method(Method[] methods, String name, Object... args) {
        List<Method> candidates = new ArrayList<Method>();
        for (Method method : methods)
            if (method.getName().equals(name) && !method.isBridge()
                && !method.isSynthetic()) candidates.add(method);
        return select(candidates, args, "method " + name);
    }
    static Constructor<?> constructor(Constructor<?>[] constructors, Object... args) {
        List<Constructor<?>> candidates = new ArrayList<Constructor<?>>();
        for (Constructor<?> constructor : constructors)
            if (!constructor.isSynthetic()) candidates.add(constructor);
        return select(candidates, args, "constructor");
    }
    private static RuntimeException failure(ReflectiveOperationException exception) {
        Throwable cause = exception instanceof InvocationTargetException
            ? exception.getCause() : exception;
        if (cause instanceof RuntimeException) return (RuntimeException) cause;
        if (cause instanceof Error) throw (Error) cause;
        return new RuntimeException(cause);
    }
    static Object call(Object object, String name, Object... args) {
        try {
            return method(object.getClass().getMethods(), name, args).invoke(object, args);
        } catch (ReflectiveOperationException exception) { throw failure(exception); }
    }
    static Object make(Class<?> type, Object... args) {
        try {
            return constructor(type.getConstructors(), args).newInstance(args);
        } catch (ReflectiveOperationException exception) { throw failure(exception); }
    }
}
