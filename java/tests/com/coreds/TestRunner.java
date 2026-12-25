package com.coreds;

import java.util.LinkedHashMap;
import java.util.Map;
import java.util.Objects;

/**
 * Zero-dependency unit test runner for Java 11.
 * Run all suites:  make test-java
 * Run one suite:   make test-java SUITE=LinearTest
 */
public class TestRunner {
    @FunctionalInterface
    public interface TestCase {
        void run() throws Exception;
    }

    public static void assertTrue(boolean cond, String msg) {
        if (!cond) {
            throw new AssertionError("expected true: " + msg);
        }
    }

    public static void assertFalse(boolean cond, String msg) {
        if (cond) {
            throw new AssertionError("expected false: " + msg);
        }
    }

    public static void assertEquals(Object expected, Object actual, String msg) {
        if (!Objects.equals(expected, actual)) {
            throw new AssertionError(msg + " — expected: " + expected + ", got: " + actual);
        }
    }

    public static void assertThrows(Class<? extends Throwable> expectedType, Runnable action, String msg) {
        try {
            action.run();
        } catch (Throwable t) {
            if (expectedType.isInstance(t)) {
                return;
            }
            throw new AssertionError(msg + " — expected " + expectedType.getSimpleName()
                    + " but got " + t.getClass().getSimpleName());
        }
        throw new AssertionError(msg + " — expected " + expectedType.getSimpleName() + " to be thrown");
    }

    private int passed = 0;
    private int failed = 0;
    private int todo = 0;

    public void runTest(String name, TestCase tc) {
        try {
            tc.run();
            passed++;
            System.out.println("  [PASS] " + name);
        } catch (UnsupportedOperationException e) {
            todo++;
            System.out.println("  [TODO] " + name + " (" + e.getMessage() + ")");
        } catch (Throwable t) {
            failed++;
            System.out.println("  [FAIL] " + name + " — " + t.getMessage());
        }
    }

    public static void main(String[] args) {
        Map<String, TestSuite> suites = new LinkedHashMap<>();
        suites.put("LinearTest", LinearTest::runAll);
        suites.put("HashingTest", HashingTest::runAll);
        suites.put("HeapTest", HeapTest::runAll);
        suites.put("TreeTest", TreeTest::runAll);
        suites.put("GraphTest", GraphTest::runAll);
        suites.put("SystemsTest", SystemsTest::runAll);

        String filter = args.length > 0 ? args[0].trim() : "";
        TestRunner runner = new TestRunner();
        boolean matched = false;

        for (Map.Entry<String, TestSuite> entry : suites.entrySet()) {
            if (!filter.isEmpty() && !entry.getKey().equalsIgnoreCase(filter)) {
                continue;
            }
            matched = true;
            System.out.println("\n=== Java: " + entry.getKey() + " ===");
            entry.getValue().run(runner);
        }

        if (!matched) {
            System.err.println("Unknown suite: " + filter);
            System.err.println("Available suites: " + String.join(", ", suites.keySet()));
            System.exit(2);
        }

        System.out.printf("%n[java] Passed: %d | Failed: %d | TODO: %d%n",
                runner.passed, runner.failed, runner.todo);
        if (runner.failed > 0 || runner.todo > 0) {
            System.exit(1);
        }
    }

    @FunctionalInterface
    public interface TestSuite {
        void run(TestRunner runner);
    }
}
