package com.coreds;

import com.coreds.heap.BinaryMinHeap;

import java.util.List;

import static com.coreds.TestRunner.assertEquals;
import static com.coreds.TestRunner.assertTrue;

public class HeapTest {
    public static void runAll(TestRunner r) {
        r.runTest("BinaryMinHeap.pushPop", HeapTest::testPushPop);
        r.runTest("BinaryMinHeap.resize", HeapTest::testResize);
        r.runTest("BinaryMinHeap.heapify", HeapTest::testHeapify);
        r.runTest("BinaryMinHeap.heapifySlow", HeapTest::testHeapifySlow);
    }

    private static void testPushPop() {
        BinaryMinHeap<Integer> h = new BinaryMinHeap<>();
        for (int x : new int[]{42, -5, 17, 0, 99, -100, 17, 3}) {
            h.push(x);
        }
        int[] expected = {-100, -5, 0, 3, 17, 17, 42, 99};
        for (int e : expected) {
            assertEquals(e, h.peek(), "peek");
            assertEquals(e, h.pop(), "pop");
        }
        assertTrue(h.isEmpty(), "empty");
    }

    private static void testResize() {
        BinaryMinHeap<Integer> h = new BinaryMinHeap<>(0);
        for (int i = 50; i >= 1; i--) {
            h.push(i);
        }
        assertEquals(50, h.size(), "size after growing from 0");
        for (int i = 1; i <= 50; i++) {
            assertEquals(i, h.pop(), "sorted pop after resize");
        }
    }

    private static void testHeapify() {
        BinaryMinHeap<Integer> h = BinaryMinHeap.heapify(List.of(9, 4, 7, 1, -2, 6, 5));
        for (int e : new int[]{-2, 1, 4, 5, 6, 7, 9}) {
            assertEquals(e, h.pop(), "heapify pop order");
        }
        assertEquals(0, h.size(), "size 0");
    }

    private static void testHeapifySlow() {
        BinaryMinHeap<Integer> h = BinaryMinHeap.heapifySlow(List.of(9, 4, 7, 1, -2, 6, 5));
        for (int e : new int[]{-2, 1, 4, 5, 6, 7, 9}) {
            assertEquals(e, h.pop(), "heapifySlow pop order");
        }
        assertEquals(0, h.size(), "size 0");
    }
}
