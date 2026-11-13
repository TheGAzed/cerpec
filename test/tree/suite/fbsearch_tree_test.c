#include <tree/fbsearch_tree.h>
#include <dodac.h>

#include <suite.h>

#define FBSEARCH_TREE_CHUNK CERPEC_CHUNK

TEST CREATE_01(void) {
    fbsearch_tree_s test = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    ASSERT_EQ(0, test.length);
    ASSERT_EQ(sizeof(int), test.size);
    ASSERT_NEQ( 0, test.size);
    ASSERT_NEQ(NULL, test.elements);

    destroy_fbsearch_tree(&test, intdst, NULL);

    PASS();
}

TEST DESTROY_01(void) {
    fbsearch_tree_s test = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    destroy_fbsearch_tree(&test, intdst, NULL);

    ASSERT_EQ(0, test.length);
    ASSERT_EQ(0, test.size);
    ASSERT_EQ(NULL, test.elements);

    PASS();
}

TEST CLEAR_01(void) {
    fbsearch_tree_s test = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    clear_fbsearch_tree(&test, intdst, NULL);

    ASSERT_EQ(0, test.length);
    ASSERT_NEQ(0, test.size);

    destroy_fbsearch_tree(&test, intdst, NULL);

    PASS();
}

TEST COPY_01(void) {
    fbsearch_tree_s test = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        insert_fbsearch_tree(&test, &i);
    }

    fbsearch_tree_s replica = copy_fbsearch_tree(&test, intcpy, NULL);

    ASSERT_EQ(test.allocator, replica.allocator);
    ASSERT_EQ(test.compare, replica.compare);
    ASSERT_EQ(test.ac, replica.ac);
    ASSERT_EQ(test.length, replica.length);
    ASSERT_EQ(test.max, replica.max);
    ASSERT_EQ(test.size, replica.size);

    destroy_fbsearch_tree(&replica, intdst, NULL);
    destroy_fbsearch_tree(&test, intdst, NULL);

    PASS();
}

TEST COPY_02(void) {
    fbsearch_tree_s test = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        insert_fbsearch_tree(&test, &i);
    }

    fbsearch_tree_s replica = copy_fbsearch_tree(&test, intcpy, NULL);

    ASSERT_EQ(test.allocator, replica.allocator);
    ASSERT_EQ(test.compare, replica.compare);
    ASSERT_EQ(test.ac, replica.ac);
    ASSERT_EQ(test.length, replica.length);
    ASSERT_EQ(test.max, replica.max);
    ASSERT_EQ(test.size, replica.size);

    destroy_fbsearch_tree(&replica, intdst, NULL);
    destroy_fbsearch_tree(&test, intdst, NULL);

    PASS();
}

TEST INSERT_01(void) {
    fbsearch_tree_s test = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        insert_fbsearch_tree(&test, &i);
    }

    destroy_fbsearch_tree(&test, intdst, NULL);

    PASS();
}

TEST INSERT_02(void) {
    fbsearch_tree_s test = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        insert_fbsearch_tree(&test, &i);
    }

    destroy_fbsearch_tree(&test, intdst, NULL);

    PASS();
}

TEST REMOVE_01(void) {
    fbsearch_tree_s test = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        insert_fbsearch_tree(&test, &i);
    }

    for (int i = FBSEARCH_TREE_CHUNK - 2; i >= 0; --i) {
        int a = 0;
        remove_fbsearch_tree(&test, &i, &a);
        ASSERT_EQ(i, a);
    }

    destroy_fbsearch_tree(&test, intdst, NULL);

    PASS();
}

TEST REMOVE_02(void) {
    fbsearch_tree_s test = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        insert_fbsearch_tree(&test, &i);
    }

    for (int i = FBSEARCH_TREE_CHUNK - 1; i >= 0; --i) {
        int a = 0;
        remove_fbsearch_tree(&test, &i, &a);
        ASSERT_EQ(i, a);
    }

    destroy_fbsearch_tree(&test, intdst, NULL);

    PASS();
}

TEST CONTAINS_01(void) {
    fbsearch_tree_s test = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        insert_fbsearch_tree(&test, &i);
    }

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        ASSERT(contains_fbsearch_tree(&test, &i));
    }

    destroy_fbsearch_tree(&test, intdst, NULL);

    PASS();
}

TEST CONTAINS_02(void) {
    fbsearch_tree_s test = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        insert_fbsearch_tree(&test, &i);
    }

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        ASSERT(contains_fbsearch_tree(&test, &i));
    }

    destroy_fbsearch_tree(&test, intdst, NULL);

    PASS();
}

TEST GET_MAX_01(void) {
    fbsearch_tree_s test = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        insert_fbsearch_tree(&test, &i);
    }

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        int b = 0;
        int * a = get_max_fbsearch_tree(&test);
        int c = *a;
        remove_fbsearch_tree(&test, a, &b);

        ASSERT_EQ(b, c);
    }

    destroy_fbsearch_tree(&test, intdst, NULL);

    PASS();
}

TEST GET_MAX_02(void) {
    fbsearch_tree_s test = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        insert_fbsearch_tree(&test, &i);
    }

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        int b = 0;
        int * a = get_max_fbsearch_tree(&test);
        int c = *a;
        remove_fbsearch_tree(&test, a, &b);

        ASSERT_EQ(b, c);
    }

    destroy_fbsearch_tree(&test, intdst, NULL);

    PASS();
}

TEST GET_MIN_01(void) {
    fbsearch_tree_s test = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        insert_fbsearch_tree(&test, &i);
    }

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        int b = 0;
        int * a = get_min_fbsearch_tree(&test);
        int c = *a;
        remove_fbsearch_tree(&test, a, &b);

        ASSERT_EQ(b, c);
    }

    destroy_fbsearch_tree(&test, intdst, NULL);

    PASS();
}

TEST GET_MIN_02(void) {
    fbsearch_tree_s test = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        insert_fbsearch_tree(&test, &i);
    }

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        int b = 0;
        int * a = get_min_fbsearch_tree(&test);
        int c = *a;
        remove_fbsearch_tree(&test, a, &b);

        ASSERT_EQ(b, c);
    }

    destroy_fbsearch_tree(&test, intdst, NULL);

    PASS();
}

TEST REMOVE_MAX_01(void) {
    fbsearch_tree_s test = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        insert_fbsearch_tree(&test, &i);
    }

    for (int i = FBSEARCH_TREE_CHUNK - 2; i >= 0; --i) {
        int a = 0;
        remove_max_fbsearch_tree(&test, &a);
        ASSERT_EQ(i, a);
    }

    destroy_fbsearch_tree(&test, intdst, NULL);

    PASS();
}

TEST REMOVE_MAX_02(void) {
    fbsearch_tree_s test = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        insert_fbsearch_tree(&test, &i);
    }

    for (int i = FBSEARCH_TREE_CHUNK - 1; i >= 0; --i) {
        int a = 0;
        remove_max_fbsearch_tree(&test, &a);
        ASSERT_EQ(i, a);
    }

    destroy_fbsearch_tree(&test, intdst, NULL);

    PASS();
}

TEST REMOVE_MIN_01(void) {
    fbsearch_tree_s test = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        insert_fbsearch_tree(&test, &i);
    }

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        int a = 0;
        remove_min_fbsearch_tree(&test, &a);
        ASSERT_EQ(i, a);
    }

    destroy_fbsearch_tree(&test, intdst, NULL);

    PASS();
}

TEST REMOVE_MIN_02(void) {
    fbsearch_tree_s test = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        insert_fbsearch_tree(&test, &i);
    }

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        int a = 0;
        remove_min_fbsearch_tree(&test, &a);
        ASSERT_EQ(i, a);
    }

    destroy_fbsearch_tree(&test, intdst, NULL);

    PASS();
}

TEST GET_FLOOR_01(void) {
    fbsearch_tree_s tree = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        insert_fbsearch_tree(&tree, &i);
    }
    const int a = (FBSEARCH_TREE_CHUNK - 1) / 2;
    int buf = 0;
    remove_fbsearch_tree(&tree, &a, &buf);

    int * floor = get_floor_fbsearch_tree(&tree, &a);
    ASSERT_EQ(a - 1, *floor);

    destroy_fbsearch_tree(&tree, intdst, NULL);

    PASS();
}

TEST GET_FLOOR_02(void) {
    fbsearch_tree_s tree = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        insert_fbsearch_tree(&tree, &i);
    }
    const int a = (FBSEARCH_TREE_CHUNK) / 2;
    int buf = 0;
    remove_fbsearch_tree(&tree, &a, &buf);

    int * floor = get_floor_fbsearch_tree(&tree, &a);
    ASSERT_EQ(a - 1, *floor);

    destroy_fbsearch_tree(&tree, intdst, NULL);

    PASS();
}

TEST GET_CEIL_01(void) {
    fbsearch_tree_s tree = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        insert_fbsearch_tree(&tree, &i);
    }
    const int a = (FBSEARCH_TREE_CHUNK - 1) / 2;
    int buf = 0;
    remove_fbsearch_tree(&tree, &a, &buf);

    int * ceil = get_ceil_fbsearch_tree(&tree, &a);
    ASSERT_EQ(a + 1, *ceil);

    destroy_fbsearch_tree(&tree, intdst, NULL);

    PASS();
}

TEST GET_CEIL_02(void) {
    fbsearch_tree_s tree = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        insert_fbsearch_tree(&tree, &i);
    }
    const int a = (FBSEARCH_TREE_CHUNK) / 2;
    int buf = 0;
    remove_fbsearch_tree(&tree, &a, &buf);

    int * ceil = get_ceil_fbsearch_tree(&tree, &a);
    ASSERT_EQ(a + 1, *ceil);

    destroy_fbsearch_tree(&tree, intdst, NULL);

    PASS();
}

TEST REMOVE_FLOOR_01(void) {
    fbsearch_tree_s tree = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        insert_fbsearch_tree(&tree, &i);
    }
    int a = 0;
    remove_max_fbsearch_tree(&tree, &a);

    while (!is_empty_fbsearch_tree(&tree)) {
        int b = 0;
        remove_floor_fbsearch_tree(&tree, &a, &b);
        ASSERT_EQ(a - 1, b);

        a = b;
    }

    destroy_fbsearch_tree(&tree, intdst, NULL);

    PASS();
}

TEST REMOVE_FLOOR_02(void) {
    fbsearch_tree_s tree = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        insert_fbsearch_tree(&tree, &i);
    }
    int a = 0;
    remove_max_fbsearch_tree(&tree, &a);

    while (!is_empty_fbsearch_tree(&tree)) {
        int b = 0;
        remove_floor_fbsearch_tree(&tree, &a, &b);
        ASSERT_EQ(a - 1, b);

        a = b;
    }

    destroy_fbsearch_tree(&tree, intdst, NULL);

    PASS();
}

TEST REMOVE_CEIL_01(void) {
    fbsearch_tree_s tree = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        insert_fbsearch_tree(&tree, &i);
    }
    int a = 0;
    remove_min_fbsearch_tree(&tree, &a);

    while (!is_empty_fbsearch_tree(&tree)) {
        int b = 0;
        remove_ceil_fbsearch_tree(&tree, &a, &b);
        ASSERT_EQ(a + 1, b);

        a = b;
    }

    destroy_fbsearch_tree(&tree, intdst, NULL);

    PASS();
}

TEST REMOVE_CEIL_02(void) {
    fbsearch_tree_s tree = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        insert_fbsearch_tree(&tree, &i);
    }
    int a = 0;
    remove_min_fbsearch_tree(&tree, &a);

    while (!is_empty_fbsearch_tree(&tree)) {
        int b = 0;
        remove_ceil_fbsearch_tree(&tree, &a, &b);
        ASSERT_EQ(a + 1, b);

        a = b;
    }

    destroy_fbsearch_tree(&tree, intdst, NULL);

    PASS();
}

TEST GET_SUCCESSOR_01(void) {
    fbsearch_tree_s tree = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        insert_fbsearch_tree(&tree, &i);
    }

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        int a = i - 1;
        int * b = get_successor_fbsearch_tree(&tree, &a);
        ASSERT_EQ(i, *b);
    }

    destroy_fbsearch_tree(&tree, intdst, NULL);

    PASS();
}

TEST GET_SUCCESSOR_02(void) {
    fbsearch_tree_s tree = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        insert_fbsearch_tree(&tree, &i);
    }

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        int a = i - 1;
        int * b = get_successor_fbsearch_tree(&tree, &a);
        ASSERT_EQ(i, *b);
    }

    destroy_fbsearch_tree(&tree, intdst, NULL);

    PASS();
}

TEST GET_PREDECESSOR_01(void) {
    fbsearch_tree_s tree = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        insert_fbsearch_tree(&tree, &i);
    }

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        int a = FBSEARCH_TREE_CHUNK - 1 - i;
        int * b = get_predecessor_fbsearch_tree(&tree, &a);
        ASSERT_EQ(a - 1, *b);
    }

    destroy_fbsearch_tree(&tree, intdst, NULL);

    PASS();
}

TEST GET_PREDECESSOR_02(void) {
    fbsearch_tree_s tree = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        insert_fbsearch_tree(&tree, &i);
    }

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        int a = FBSEARCH_TREE_CHUNK - i;
        int * b = get_predecessor_fbsearch_tree(&tree, &a);
        ASSERT_EQ(a - 1, *b);
    }

    destroy_fbsearch_tree(&tree, intdst, NULL);

    PASS();
}

TEST REMOVE_SUCCESSOR_01(void) {
    fbsearch_tree_s tree = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        insert_fbsearch_tree(&tree, &i);
    }

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        int a = i - 1, b = 0;
        remove_successor_fbsearch_tree(&tree, &a, &b);
        ASSERT_EQ(i, b);
    }

    destroy_fbsearch_tree(&tree, intdst, NULL);

    PASS();
}

TEST REMOVE_SUCCESSOR_02(void) {
    fbsearch_tree_s tree = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        insert_fbsearch_tree(&tree, &i);
    }

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        int a = i - 1, b = 0;
        remove_successor_fbsearch_tree(&tree, &a, &b);
        ASSERT_EQ(i, b);
    }

    destroy_fbsearch_tree(&tree, intdst, NULL);

    PASS();
}

TEST REMOVE_PREDECESSOR_01(void) {
    fbsearch_tree_s tree = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        insert_fbsearch_tree(&tree, &i);
    }

    for (int i = 0; i < FBSEARCH_TREE_CHUNK - 1; ++i) {
        int a = FBSEARCH_TREE_CHUNK - 1 - i, b = 0;
        remove_predecessor_fbsearch_tree(&tree, &a, &b);
        ASSERT_EQ(a - 1, b);
    }

    destroy_fbsearch_tree(&tree, intdst, NULL);

    PASS();
}

TEST REMOVE_PREDECESSOR_02(void) {
    fbsearch_tree_s tree = create_fbsearch_tree(sizeof(int), CERPEC_CHUNK, intcmp, NULL);

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        insert_fbsearch_tree(&tree, &i);
    }

    for (int i = 0; i < FBSEARCH_TREE_CHUNK; ++i) {
        int a = FBSEARCH_TREE_CHUNK - i, b = 0;
        remove_predecessor_fbsearch_tree(&tree, &a, &b);
        ASSERT_EQ(a - 1, b);
    }

    destroy_fbsearch_tree(&tree, intdst, NULL);

    PASS();
}

SUITE (fbsearch_tree_test) {
    RUN_TEST(CREATE_01); RUN_TEST(DESTROY_01); RUN_TEST(CLEAR_01);
    RUN_TEST(COPY_01); RUN_TEST(COPY_02);
    RUN_TEST(INSERT_01); RUN_TEST(INSERT_02);
    RUN_TEST(REMOVE_01); RUN_TEST(REMOVE_02);
    RUN_TEST(CONTAINS_01); RUN_TEST(CONTAINS_02);
    RUN_TEST(GET_MAX_01); RUN_TEST(GET_MAX_02);
    RUN_TEST(GET_MIN_01); RUN_TEST(GET_MIN_02);
    RUN_TEST(REMOVE_MAX_01); RUN_TEST(REMOVE_MAX_02);
    RUN_TEST(REMOVE_MIN_01); RUN_TEST(REMOVE_MIN_02);
    RUN_TEST(GET_FLOOR_01); RUN_TEST(GET_FLOOR_02);
    RUN_TEST(GET_CEIL_01); RUN_TEST(GET_CEIL_02);
    RUN_TEST(REMOVE_FLOOR_01); RUN_TEST(REMOVE_FLOOR_02);
    RUN_TEST(REMOVE_CEIL_01); RUN_TEST(REMOVE_CEIL_02);
    RUN_TEST(GET_SUCCESSOR_01); RUN_TEST(GET_SUCCESSOR_02);
    RUN_TEST(GET_PREDECESSOR_01); RUN_TEST(GET_PREDECESSOR_02);
    RUN_TEST(REMOVE_SUCCESSOR_01); RUN_TEST(REMOVE_SUCCESSOR_02);
    RUN_TEST(REMOVE_PREDECESSOR_01); RUN_TEST(REMOVE_PREDECESSOR_02);
}
