package com.coreds;

import com.coreds.tree.AvlTree;
import com.coreds.tree.BinarySearchTree;
import com.coreds.tree.DisjointSet;
import com.coreds.tree.Trie;

import java.util.List;

import static com.coreds.TestRunner.assertEquals;
import static com.coreds.TestRunner.assertFalse;
import static com.coreds.TestRunner.assertTrue;

public class TreeTest {
    public static void runAll(TestRunner r) {
        r.runTest("BinarySearchTree", TreeTest::testBst);
        r.runTest("AvlTree", TreeTest::testAvl);
        r.runTest("Trie", TreeTest::testTrie);
        r.runTest("DisjointSet", TreeTest::testDisjointSet);
    }

    private static void testBst() {
        BinarySearchTree<Integer, String> bst = new BinarySearchTree<>();
        for (int k : new int[]{50, 30, 70, 20, 40, 60, 80, 65}) {
            bst.put(k, "v" + k);
        }
        assertEquals(8, bst.size(), "size");
        assertEquals(20, bst.minKey(), "minKey");
        assertEquals(80, bst.maxKey(), "maxKey");
        assertTrue(bst.remove(20), "remove leaf");
        assertTrue(bst.remove(60), "remove 1-child");
        assertTrue(bst.remove(50), "remove 2-child root");
        assertFalse(bst.remove(999), "remove missing");
        assertEquals(List.of(30, 40, 65, 70, 80), bst.inorderKeys(), "inorder after deletes");
    }

    private static void testAvl() {
        AvlTree<Integer, Integer> avl = new AvlTree<>();
        for (int i = 1; i <= 1000; i++) {
            avl.put(i, i * 2);
        }
        assertEquals(1000, avl.size(), "size");
        assertTrue(avl.isBalanced(), "balanced after sorted inserts");
        assertTrue(avl.height() <= 14, "AVL height bound for 1000 nodes");
        for (int i = 1; i <= 500; i += 2) {
            assertTrue(avl.remove(i), "remove " + i);
        }
        assertTrue(avl.isBalanced(), "balanced after deletes");
        assertEquals(750, avl.size(), "size after deletes");
    }

    private static void testTrie() {
        Trie trie = new Trie();
        assertTrue(trie.insert("car"), "insert car");
        assertTrue(trie.insert("card"), "insert card");
        assertTrue(trie.insert("cat"), "insert cat");
        assertEquals(3, trie.size(), "size");
        assertTrue(trie.contains("car"), "contains car");
        assertFalse(trie.contains("ca"), "prefix is not word");
        assertTrue(trie.startsWith("ca"), "startsWith ca");
        assertTrue(trie.remove("car"), "remove prefix word");
        assertFalse(trie.contains("car"), "car removed");
        assertTrue(trie.contains("card"), "card preserved");
        assertTrue(trie.startsWith("car"), "prefix car still exists");
    }

    private static void testDisjointSet() {
        DisjointSet ds = new DisjointSet(6);
        assertEquals(6, ds.components(), "initial components");
        assertTrue(ds.union(0, 1), "union 0-1");
        assertTrue(ds.union(1, 2), "union 1-2");
        assertFalse(ds.union(0, 2), "redundant union");
        assertTrue(ds.connected(0, 2), "0 connected to 2");
        assertEquals(4, ds.components(), "4 components");
        assertTrue(ds.union(3, 4), "union 3-4");
        assertTrue(ds.union(2, 4), "union 2-4");
        assertEquals(2, ds.components(), "2 components");
        assertFalse(ds.connected(0, 5), "5 isolated");
    }
}
