package com.coreds;

import com.coreds.linear.ArrayDeque;
import com.coreds.linear.ArrayStack;
import com.coreds.linear.DoublyLinkedList;
import com.coreds.linear.DynamicArray;
import com.coreds.linear.RingBuffer;
import com.coreds.linear.SinglyLinkedList;

import java.util.NoSuchElementException;

import static com.coreds.TestRunner.assertEquals;
import static com.coreds.TestRunner.assertFalse;
import static com.coreds.TestRunner.assertThrows;
import static com.coreds.TestRunner.assertTrue;

public class LinearTest {
    public static void runAll(TestRunner r) {
        r.runTest("DynamicArray", LinearTest::testDynamicArray);
        r.runTest("SinglyLinkedList", LinearTest::testSinglyLinkedList);
        r.runTest("DoublyLinkedList", LinearTest::testDoublyLinkedList);
        r.runTest("ArrayStack", LinearTest::testArrayStack);
        r.runTest("ArrayDeque", LinearTest::testArrayDeque);
        r.runTest("RingBuffer", LinearTest::testRingBuffer);
    }

    private static void testDynamicArray() {
        DynamicArray<Integer> arr = new DynamicArray<>(2);
        assertTrue(arr.isEmpty(), "initially empty");
        for (int i = 0; i < 64; i++) {
            arr.pushBack(i * 10);
        }
        assertEquals(64, arr.size(), "size after push");
        assertEquals(500, arr.get(50), "get(50)");
        arr.set(50, 999);
        assertEquals(999, arr.get(50), "set(50)");
        arr.insert(0, -1);
        assertEquals(-1, arr.get(0), "insert at front");
        assertEquals(-1, arr.removeAt(0), "removeAt(0)");
        int peakCap = arr.capacity();
        for (int i = 0; i < 56; i++) {
            arr.popBack();
        }
        assertTrue(arr.capacity() < peakCap, "shrink hysteresis");
        assertTrue(arr.capacity() >= 8, "minimum capacity floor");
        arr.clear();
        assertEquals(0, arr.size(), "clear resets size");
        assertThrows(NoSuchElementException.class, arr::popBack, "pop on empty");
    }

    private static void testSinglyLinkedList() {
        SinglyLinkedList<Integer> list = new SinglyLinkedList<>();
        list.pushBack(2);
        list.pushFront(1);
        list.pushBack(3);
        list.pushBack(4);
        list.reverse();
        assertEquals(4, list.get(0), "reversed[0]");
        assertEquals(1, list.get(3), "reversed[3]");
        assertTrue(list.removeValue(3), "removeValue existing");
        assertFalse(list.removeValue(99), "removeValue missing");
        assertEquals(4, list.popFront(), "popFront");
        assertEquals(1, list.popBack(), "popBack");
        assertEquals(1, list.size(), "remaining size");
    }

    private static void testDoublyLinkedList() {
        DoublyLinkedList<String> list = new DoublyLinkedList<>();
        list.pushBack("b");
        list.pushFront("a");
        list.pushBack("c");
        assertEquals(3, list.size(), "size");
        assertEquals("b", list.get(1), "get(1)");
        assertEquals("c", list.popBack(), "popBack");
        assertEquals("a", list.popFront(), "popFront");
        assertEquals("b", list.popBack(), "last popBack");
        assertTrue(list.isEmpty(), "empty");
    }

    private static void testArrayStack() {
        ArrayStack<Integer> s = new ArrayStack<>();
        for (int i = 1; i <= 30; i++) {
            s.push(i);
        }
        assertEquals(30, s.peek(), "peek");
        for (int i = 30; i >= 1; i--) {
            assertEquals(i, s.pop(), "pop order");
        }
        assertTrue(s.isEmpty(), "empty after pops");
    }

    private static void testArrayDeque() {
        ArrayDeque<Integer> dq = new ArrayDeque<>();
        dq.pushBack(1);
        dq.pushBack(2);
        assertEquals(1, dq.popFront(), "popFront 1");
        for (int i = 3; i <= 20; i++) {
            dq.pushBack(i);
        }
        dq.pushFront(1);
        assertEquals(1, dq.peekFront(), "peekFront");
        assertEquals(20, dq.peekBack(), "peekBack");
        for (int i = 1; i <= 20; i++) {
            assertEquals(i, dq.popFront(), "FIFO order after wrap+resize");
        }
        assertTrue(dq.isEmpty(), "empty");
    }

    private static void testRingBuffer() {
        RingBuffer<Integer> rb = new RingBuffer<>(3);
        assertTrue(rb.offer(1), "offer 1");
        assertTrue(rb.offer(2), "offer 2");
        assertTrue(rb.offer(3), "offer 3");
        assertFalse(rb.offer(4), "offer when full");
        assertTrue(rb.isFull(), "isFull");
        rb.pushOverwrite(4);
        assertEquals(2, rb.peek(), "oldest overwritten");
        assertEquals(2, rb.poll(), "poll 2");
        assertEquals(3, rb.poll(), "poll 3");
        assertEquals(4, rb.poll(), "poll 4");
        assertTrue(rb.isEmpty(), "empty");
    }
}
