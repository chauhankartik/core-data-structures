package com.coreds;

import com.coreds.systems.BloomFilter;
import com.coreds.systems.FenwickTree;
import com.coreds.systems.LruCache;
import com.coreds.systems.SegmentTree;

import java.nio.charset.StandardCharsets;

import static com.coreds.TestRunner.assertEquals;
import static com.coreds.TestRunner.assertFalse;
import static com.coreds.TestRunner.assertTrue;

public class SystemsTest {
    public static void runAll(TestRunner r) {
        r.runTest("LruCache", SystemsTest::testLruCache);
        r.runTest("FenwickTree", SystemsTest::testFenwickTree);
        r.runTest("SegmentTree", SystemsTest::testSegmentTree);
        r.runTest("BloomFilter", SystemsTest::testBloomFilter);
    }

    private static void testLruCache() {
        LruCache<String, Integer> cache = new LruCache<>(2);
        cache.put("a", 1);
        cache.put("b", 2);
        assertEquals(1, cache.get("a"), "accessing a refreshes it");
        cache.put("c", 3); // evicts b
        assertEquals(null, cache.get("b"), "b evicted");
        assertEquals(1, cache.get("a"), "a kept");
        assertEquals(3, cache.get("c"), "c kept");
        cache.put("a", 10); // refreshes a
        cache.put("d", 4);  // evicts c
        assertEquals(null, cache.get("c"), "c evicted");
        assertEquals(10, cache.get("a"), "a updated");
    }

    private static void testFenwickTree() {
        FenwickTree ft = FenwickTree.fromArray(new long[]{3, 2, -1, 6, 5, 4, -3, 3});
        assertEquals(0L, ft.prefixSum(0), "prefix 0");
        assertEquals(10L, ft.prefixSum(4), "prefix 4");
        assertEquals(14L, ft.rangeSum(2, 6), "range [2, 6)");
        ft.add(3, 4);
        assertEquals(18L, ft.rangeSum(2, 6), "range after add");
    }

    private static void testSegmentTree() {
        SegmentTree st = new SegmentTree(new long[]{5, 8, 6, 3, 2, 7, 2, 6});
        assertEquals(39L, st.querySum(0, 8), "total sum");
        assertEquals(11L, st.querySum(2, 5), "range [2, 5)");
        assertEquals(0L, st.querySum(3, 3), "empty range");
        st.set(3, 10);
        assertEquals(18L, st.querySum(2, 5), "range after set");
        assertEquals(46L, st.querySum(0, 8), "total after set");
    }

    private static void testBloomFilter() {
        BloomFilter bf = new BloomFilter(1000, 0.01);
        for (int i = 0; i < 1000; i++) {
            bf.add(("item_" + i).getBytes(StandardCharsets.UTF_8));
        }
        for (int i = 0; i < 1000; i++) {
            assertTrue(bf.mightContain(("item_" + i).getBytes(StandardCharsets.UTF_8)),
                    "zero false negatives");
        }
        int fps = 0;
        for (int i = 0; i < 1000; i++) {
            if (bf.mightContain(("other_" + i).getBytes(StandardCharsets.UTF_8))) {
                fps++;
            }
        }
        assertTrue(fps < 50, "false positive rate under 5% (target 1%)");
        bf.clear();
        assertFalse(bf.mightContain("item_0".getBytes(StandardCharsets.UTF_8)), "empty after clear");
    }
}
