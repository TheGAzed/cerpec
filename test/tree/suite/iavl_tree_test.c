#include <tree/iavl_tree.h>
#include <dodac.h>

#include <suite.h>

TEST CREATE_01(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    ASSERT_EQ(0, test.capacity);
    ASSERT_EQ(0, test.length);
    ASSERT_EQ(sizeof(int), test.size);
    ASSERT_NEQ(0, test.size);
    ASSERT_EQ(NULL, test.elements);

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST DESTROY_01(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    destroy_iavl_tree(&test, intdst, NULL);

    ASSERT_EQ(0, test.capacity);
    ASSERT_EQ(0, test.length);
    ASSERT_EQ(0, test.size);
    ASSERT_EQ(NULL, test.elements);

    PASS();
}

TEST CLEAR_01(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    clear_iavl_tree(&test, intdst, NULL);

    ASSERT_EQ(0, test.length);
    ASSERT_NEQ(0, test.size);

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST COPY_01(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        insert_iavl_tree(&test, &i);
    }

    iavl_tree_s replica = copy_iavl_tree(&test, intcpy, NULL);

    ASSERT_EQ(test.allocator, replica.allocator);
    ASSERT_EQ(test.compare, replica.compare);
    ASSERT_EQ(test.ac, replica.ac);
    ASSERT_EQ(test.length, replica.length);
    ASSERT_EQ(test.size, replica.size);

    destroy_iavl_tree(&replica, intdst, NULL);
    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST COPY_02(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        insert_iavl_tree(&test, &i);
    }

    iavl_tree_s replica = copy_iavl_tree(&test, intcpy, NULL);

    ASSERT_EQ(test.allocator, replica.allocator);
    ASSERT_EQ(test.compare, replica.compare);
    ASSERT_EQ(test.ac, replica.ac);
    ASSERT_EQ(test.length, replica.length);
    ASSERT_EQ(test.size, replica.size);

    destroy_iavl_tree(&replica, intdst, NULL);
    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST COPY_03(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        insert_iavl_tree(&test, &i);
    }

    iavl_tree_s replica = copy_iavl_tree(&test, intcpy, NULL);

    ASSERT_EQ(test.allocator, replica.allocator);
    ASSERT_EQ(test.compare, replica.compare);
    ASSERT_EQ(test.ac, replica.ac);
    ASSERT_EQ(test.length, replica.length);
    ASSERT_EQ(test.size, replica.size);

    destroy_iavl_tree(&replica, intdst, NULL);
    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST INSERT_01(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        insert_iavl_tree(&test, &i);
    }

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST INSERT_02(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        insert_iavl_tree(&test, &i);
    }

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST INSERT_03(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        insert_iavl_tree(&test, &i);
    }

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST REMOVE_01(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        insert_iavl_tree(&test, &i);
    }

    for (int i = IAVL_TREE_CHUNK - 2; i >= 0; --i) {
        int a = 0;
        remove_iavl_tree(&test, &i, &a);
        ASSERT_EQ(i, a);
    }

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST REMOVE_02(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        insert_iavl_tree(&test, &i);
    }

    for (int i = IAVL_TREE_CHUNK - 1; i >= 0; --i) {
        int a = 0;
        remove_iavl_tree(&test, &i, &a);
        ASSERT_EQ(i, a);
    }

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST REMOVE_03(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        insert_iavl_tree(&test, &i);
    }

    for (int i = IAVL_TREE_CHUNK; i >= 0; --i) {
        int a = 0;
        remove_iavl_tree(&test, &i, &a);
        ASSERT_EQ(i, a);
    }

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST CONTAINS_01(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        insert_iavl_tree(&test, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        ASSERT(contains_iavl_tree(&test, &i));
    }

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST CONTAINS_02(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        insert_iavl_tree(&test, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        ASSERT(contains_iavl_tree(&test, &i));
    }

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST CONTAINS_03(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        insert_iavl_tree(&test, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        ASSERT(contains_iavl_tree(&test, &i));
    }

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST GET_MAX_01(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        insert_iavl_tree(&test, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        int b = 0;
        int * a = get_max_iavl_tree(&test);
        int c = *a;
        remove_iavl_tree(&test, a, &b);

        ASSERT_EQ(b, c);
    }

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST GET_MAX_02(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        insert_iavl_tree(&test, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        int b = 0;
        int * a = get_max_iavl_tree(&test);
        int c = *a;
        remove_iavl_tree(&test, a, &b);

        ASSERT_EQ(b, c);
    }

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST GET_MAX_03(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        insert_iavl_tree(&test, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        int b = 0;
        int * a = get_max_iavl_tree(&test);
        int c = *a;
        remove_iavl_tree(&test, a, &b);

        ASSERT_EQ(b, c);
    }

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST GET_MIN_01(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        insert_iavl_tree(&test, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        int b = 0;
        int * a = get_min_iavl_tree(&test);
        int c = *a;
        remove_iavl_tree(&test, a, &b);

        ASSERT_EQ(b, c);
    }

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST GET_MIN_02(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        insert_iavl_tree(&test, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        int b = 0;
        int * a = get_min_iavl_tree(&test);
        int c = *a;
        remove_iavl_tree(&test, a, &b);

        ASSERT_EQ(b, c);
    }

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST GET_MIN_03(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        insert_iavl_tree(&test, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        int b = 0;
        int * a = get_min_iavl_tree(&test);
        int c = *a;
        remove_iavl_tree(&test, a, &b);

        ASSERT_EQ(b, c);
    }

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST REMOVE_MAX_01(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        insert_iavl_tree(&test, &i);
    }

    for (int i = IAVL_TREE_CHUNK - 2; i >= 0; --i) {
        int a = 0;
        remove_max_iavl_tree(&test, &a);
        ASSERT_EQ(i, a);
    }

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST REMOVE_MAX_02(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        insert_iavl_tree(&test, &i);
    }

    for (int i = IAVL_TREE_CHUNK - 1; i >= 0; --i) {
        int a = 0;
        remove_max_iavl_tree(&test, &a);
        ASSERT_EQ(i, a);
    }

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST REMOVE_MAX_03(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        insert_iavl_tree(&test, &i);
    }

    for (int i = IAVL_TREE_CHUNK; i >= 0; --i) {
        int a = 0;
        remove_max_iavl_tree(&test, &a);
        ASSERT_EQ(i, a);
    }

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST REMOVE_MIN_01(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        insert_iavl_tree(&test, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        int a = 0;
        remove_min_iavl_tree(&test, &a);
        ASSERT_EQ(i, a);
    }

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST REMOVE_MIN_02(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        insert_iavl_tree(&test, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        int a = 0;
        remove_min_iavl_tree(&test, &a);
        ASSERT_EQ(i, a);
    }

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST REMOVE_MIN_03(void) {
    iavl_tree_s test = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        insert_iavl_tree(&test, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        int a = 0;
        remove_min_iavl_tree(&test, &a);
        ASSERT_EQ(i, a);
    }

    destroy_iavl_tree(&test, intdst, NULL);

    PASS();
}

TEST GET_FLOOR_01(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        insert_iavl_tree(&tree, &i);
    }
    const int a = (IAVL_TREE_CHUNK - 1) / 2;
    int buf = 0;
    remove_iavl_tree(&tree, &a, &buf);

    int * floor = get_floor_iavl_tree(&tree, &a);
    ASSERT_EQ(a - 1, *floor);

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST GET_FLOOR_02(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        insert_iavl_tree(&tree, &i);
    }
    const int a = (IAVL_TREE_CHUNK) / 2;
    int buf = 0;
    remove_iavl_tree(&tree, &a, &buf);

    int * floor = get_floor_iavl_tree(&tree, &a);
    ASSERT_EQ(a - 1, *floor);

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST GET_FLOOR_03(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        insert_iavl_tree(&tree, &i);
    }
    const int a = (IAVL_TREE_CHUNK + 1) / 2;
    int buf = 0;
    remove_iavl_tree(&tree, &a, &buf);

    int * floor = get_floor_iavl_tree(&tree, &a);
    ASSERT_EQ(a - 1, *floor);

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST GET_CEIL_01(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        insert_iavl_tree(&tree, &i);
    }
    const int a = (IAVL_TREE_CHUNK - 1) / 2;
    int buf = 0;
    remove_iavl_tree(&tree, &a, &buf);

    int * ceil = get_ceil_iavl_tree(&tree, &a);
    ASSERT_EQ(a + 1, *ceil);

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST GET_CEIL_02(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        insert_iavl_tree(&tree, &i);
    }
    const int a = (IAVL_TREE_CHUNK) / 2;
    int buf = 0;
    remove_iavl_tree(&tree, &a, &buf);

    int * ceil = get_ceil_iavl_tree(&tree, &a);
    ASSERT_EQ(a + 1, *ceil);

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST GET_CEIL_03(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        insert_iavl_tree(&tree, &i);
    }
    const int a = (IAVL_TREE_CHUNK + 1) / 2;
    int buf = 0;
    remove_iavl_tree(&tree, &a, &buf);

    int * ceil = get_ceil_iavl_tree(&tree, &a);
    ASSERT_EQ(a + 1, *ceil);

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST REMOVE_FLOOR_01(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        insert_iavl_tree(&tree, &i);
    }
    int a = 0;
    remove_max_iavl_tree(&tree, &a);

    while (!is_empty_iavl_tree(&tree)) {
        int b = 0;
        remove_floor_iavl_tree(&tree, &a, &b);
        ASSERT_EQ(a - 1, b);

        a = b;
    }

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST REMOVE_FLOOR_02(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        insert_iavl_tree(&tree, &i);
    }
    int a = 0;
    remove_max_iavl_tree(&tree, &a);

    while (!is_empty_iavl_tree(&tree)) {
        int b = 0;
        remove_floor_iavl_tree(&tree, &a, &b);
        ASSERT_EQ(a - 1, b);

        a = b;
    }

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST REMOVE_FLOOR_03(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        insert_iavl_tree(&tree, &i);
    }
    int a = 0;
    remove_max_iavl_tree(&tree, &a);

    while (!is_empty_iavl_tree(&tree)) {
        int b = 0;
        remove_floor_iavl_tree(&tree, &a, &b);
        ASSERT_EQ(a - 1, b);

        a = b;
    }

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST REMOVE_CEIL_01(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        insert_iavl_tree(&tree, &i);
    }
    int a = 0;
    remove_min_iavl_tree(&tree, &a);

    while (!is_empty_iavl_tree(&tree)) {
        int b = 0;
        remove_ceil_iavl_tree(&tree, &a, &b);
        ASSERT_EQ(a + 1, b);

        a = b;
    }

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST REMOVE_CEIL_02(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        insert_iavl_tree(&tree, &i);
    }
    int a = 0;
    remove_min_iavl_tree(&tree, &a);

    while (!is_empty_iavl_tree(&tree)) {
        int b = 0;
        remove_ceil_iavl_tree(&tree, &a, &b);
        ASSERT_EQ(a + 1, b);

        a = b;
    }

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST REMOVE_CEIL_03(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        insert_iavl_tree(&tree, &i);
    }
    int a = 0;
    remove_min_iavl_tree(&tree, &a);

    while (!is_empty_iavl_tree(&tree)) {
        int b = 0;
        remove_ceil_iavl_tree(&tree, &a, &b);
        ASSERT_EQ(a + 1, b);

        a = b;
    }

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST GET_SUCCESSOR_01(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        insert_iavl_tree(&tree, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        int a = i - 1;
        int * b = get_successor_iavl_tree(&tree, &a);
        ASSERT_EQ(i, *b);
    }

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST GET_SUCCESSOR_02(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        insert_iavl_tree(&tree, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        int a = i - 1;
        int * b = get_successor_iavl_tree(&tree, &a);
        ASSERT_EQ(i, *b);
    }

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST GET_SUCCESSOR_03(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        insert_iavl_tree(&tree, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        int a = i - 1;
        int * b = get_successor_iavl_tree(&tree, &a);
        ASSERT_EQ(i, *b);
    }

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST GET_PREDECESSOR_01(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        insert_iavl_tree(&tree, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        int a = IAVL_TREE_CHUNK - 1 - i;
        int * b = get_predecessor_iavl_tree(&tree, &a);
        ASSERT_EQ(a - 1, *b);
    }

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST GET_PREDECESSOR_02(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        insert_iavl_tree(&tree, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        int a = IAVL_TREE_CHUNK - i;
        int * b = get_predecessor_iavl_tree(&tree, &a);
        ASSERT_EQ(a - 1, *b);
    }

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST GET_PREDECESSOR_03(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        insert_iavl_tree(&tree, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        int a = IAVL_TREE_CHUNK + 1 - i;
        int * b = get_predecessor_iavl_tree(&tree, &a);
        ASSERT_EQ(a - 1, *b);
    }

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST REMOVE_SUCCESSOR_01(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        insert_iavl_tree(&tree, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        int a = i - 1, b = 0;
        remove_successor_iavl_tree(&tree, &a, &b);
        ASSERT_EQ(i, b);
    }

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST REMOVE_SUCCESSOR_02(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        insert_iavl_tree(&tree, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        int a = i - 1, b = 0;
        remove_successor_iavl_tree(&tree, &a, &b);
        ASSERT_EQ(i, b);
    }

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST REMOVE_SUCCESSOR_03(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        insert_iavl_tree(&tree, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        int a = i - 1, b = 0;
        remove_successor_iavl_tree(&tree, &a, &b);
        ASSERT_EQ(i, b);
    }

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST REMOVE_PREDECESSOR_01(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        insert_iavl_tree(&tree, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK - 1; ++i) {
        int a = IAVL_TREE_CHUNK - 1 - i, b = 0;
        remove_predecessor_iavl_tree(&tree, &a, &b);
        ASSERT_EQ(a - 1, b);
    }

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST REMOVE_PREDECESSOR_02(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        insert_iavl_tree(&tree, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK; ++i) {
        int a = IAVL_TREE_CHUNK - i, b = 0;
        remove_predecessor_iavl_tree(&tree, &a, &b);
        ASSERT_EQ(a - 1, b);
    }

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

TEST REMOVE_PREDECESSOR_03(void) {
    iavl_tree_s tree = create_iavl_tree(sizeof(int), intcmp, NULL);

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        insert_iavl_tree(&tree, &i);
    }

    for (int i = 0; i < IAVL_TREE_CHUNK + 1; ++i) {
        int a = IAVL_TREE_CHUNK + 1 - i, b = 0;
        remove_predecessor_iavl_tree(&tree, &a, &b);
        ASSERT_EQ(a - 1, b);
    }

    destroy_iavl_tree(&tree, intdst, NULL);

    PASS();
}

SUITE (iavl_tree_test) {
    RUN_TEST(CREATE_01); RUN_TEST(DESTROY_01); RUN_TEST(CLEAR_01);
    RUN_TEST(COPY_01); RUN_TEST(COPY_02); RUN_TEST(COPY_03);
    RUN_TEST(INSERT_01); RUN_TEST(INSERT_02); RUN_TEST(INSERT_03);
    RUN_TEST(REMOVE_01); RUN_TEST(REMOVE_02); RUN_TEST(REMOVE_03);
    RUN_TEST(CONTAINS_01); RUN_TEST(CONTAINS_02); RUN_TEST(CONTAINS_03);
    RUN_TEST(GET_MAX_01); RUN_TEST(GET_MAX_02); RUN_TEST(GET_MAX_03);
    RUN_TEST(GET_MIN_01); RUN_TEST(GET_MIN_02); RUN_TEST(GET_MIN_03);
    RUN_TEST(REMOVE_MAX_01); RUN_TEST(REMOVE_MAX_02); RUN_TEST(REMOVE_MAX_03);
    RUN_TEST(REMOVE_MIN_01); RUN_TEST(REMOVE_MIN_02); RUN_TEST(REMOVE_MIN_03);
    RUN_TEST(GET_FLOOR_01); RUN_TEST(GET_FLOOR_02); RUN_TEST(GET_FLOOR_03);
    RUN_TEST(GET_CEIL_01); RUN_TEST(GET_CEIL_02); RUN_TEST(GET_CEIL_03);
    RUN_TEST(REMOVE_FLOOR_01); RUN_TEST(REMOVE_FLOOR_02); RUN_TEST(REMOVE_FLOOR_03);
    RUN_TEST(REMOVE_CEIL_01); RUN_TEST(REMOVE_CEIL_02); RUN_TEST(REMOVE_CEIL_03);
    RUN_TEST(GET_SUCCESSOR_01); RUN_TEST(GET_SUCCESSOR_02); RUN_TEST(GET_SUCCESSOR_03);
    RUN_TEST(GET_PREDECESSOR_01); RUN_TEST(GET_PREDECESSOR_02); RUN_TEST(GET_PREDECESSOR_03);
    RUN_TEST(REMOVE_SUCCESSOR_01); RUN_TEST(REMOVE_SUCCESSOR_02); RUN_TEST(REMOVE_SUCCESSOR_03);
    RUN_TEST(REMOVE_PREDECESSOR_01); RUN_TEST(REMOVE_PREDECESSOR_02); RUN_TEST(REMOVE_PREDECESSOR_03);
}
