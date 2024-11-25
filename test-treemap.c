#include <check.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "place.h"
#include "split.h"

// Create mock TreeNode data for testing
TreeNode *create_test_tree() {
    TreeNode *root = malloc(sizeof(TreeNode));
    root->value = 20.0;
    root->child_count = 2;
    root->children = malloc(root->child_count * sizeof(TreeNode *));

    TreeNode *child1 = malloc(sizeof(TreeNode));
    child1->value = 6.0;
    child1->child_count = 0;
    child1->children = NULL;

    TreeNode *child2 = malloc(sizeof(TreeNode));
    child2->value = 14.0;
    child2->child_count = 0;
    child2->children = NULL;

    root->children[0] = child1;
    root->children[1] = child2;

    return root;
}

void free_test_tree(TreeNode *root) {
    if (!root) return;
    for (int i = 0; i < root->child_count; i++) {
        free_test_tree(root->children[i]);
    }
    free(root->children);
    free(root);
}

// Test the functionality of the place function
START_TEST(test_place_functionality) {
    TreeNode *root = create_test_tree();

    // Run the `place` function
    place(root, 0.0, 0.0, 1.0, 1.0, 'W');

    // Assertions: Verify child placement based on proportions
    ck_assert_double_eq_tol(root->children[0]->value / root->value, 0.3, 1e-9); // 6/20
    ck_assert_double_eq_tol(root->children[1]->value / root->value, 0.7, 1e-9); // 14/20

    // Free memory
    free_test_tree(root);
}
END_TEST

// Add more tests as necessary
Suite *treemap_suite(void) {
    Suite *s;
    TCase *tc_core;

    s = suite_create("TreemapTests");
    tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_place_functionality);

    suite_add_tcase(s, tc_core);
    return s;
}

int main(void) {
    int number_failed;
    Suite *s;
    SRunner *sr;

    s = treemap_suite();
    sr = srunner_create(s);

    srunner_run_all(sr, CK_NORMAL);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);
    return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
