package com.coreds;

import com.coreds.hashing.ChainingHashMap;
import com.coreds.hashing.OpenAddressingHashMap;

import static com.coreds.TestRunner.assertEquals;
import static com.coreds.TestRunner.assertFalse;
import static com.coreds.TestRunner.assertTrue;

public class HashingTest {
    public static void runAll(TestRunner r) {
        r.runTest("ChainingHashMap", HashingTest::testChaining);
        r.runTest("OpenAddressingHashMap", HashingTest::testOpenAddressing);
    }

    private static void testChaining() {
        ChainingHashMap<String, Integer> map = new ChainingHashMap<>();
        for (int i = 0; i < 300; i++) {
            map.put("k" + i, i * 2);
        }
        assertEquals(300, map.size(), "size after inserts");
        map.put("k42", 4242);
        assertEquals(300, map.size(), "update does not increase size");
        assertEquals(4242, map.get("k42"), "updated value");
        assertEquals(20, map.remove("k10"), "remove returns previous");
        assertFalse(map.containsKey("k10"), "removed key gone");
        assertEquals(299, map.size(), "size after remove");
    }

    private static void testOpenAddressing() {
        OpenAddressingHashMap<String, Integer> map = new OpenAddressingHashMap<>();
        for (int i = 0; i < 400; i++) {
            map.put("item_" + i, i * 3);
        }
        for (int i = 0; i < 400; i += 2) {
            assertEquals(i * 3, map.remove("item_" + i), "remove even key");
        }
        assertEquals(200, map.size(), "size after removing evens");
        for (int i = 1; i < 400; i += 2) {
            assertTrue(map.containsKey("item_" + i), "odd key still present across tombstones");
            assertEquals(i * 3, map.get("item_" + i), "odd key value");
        }
        map.put("item_1", 9999);
        assertEquals(200, map.size(), "re-put across tombstone does not duplicate");
        assertEquals(9999, map.get("item_1"), "updated value");
    }
}
