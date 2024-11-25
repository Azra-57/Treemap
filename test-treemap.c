#include <check.h>
#include <stdlib.h>
#include "split.h"
#include "place.h"

// Test the place function with WNES directions
START_TEST(test_place_WNES) {
    // Example data
    DataElement data[] = {{3, "Ali"}, {5, "Bob"}, {4, "Cai"}, {2, "Dan"}, {6, "Eva"}};
    TreeNode *root = split_binary(data, 0, 4); // Create a binary split tree
    ck_assert_ptr_nonnull(root);

    // Apply the place function
    place(root, 0.0, 0.0, 1.0, 1.0, 'W');

    // Check placements of children
    // First child
    ck_assert_double_eq_tol(root->children[0]->x, 0.0, 1e-9);
    ck_assert_double_eq_tol(root->children[0]->y, 0.0, 1e-9);
    ck_assert_double_eq_tol(root->children[0]->w, 0.3, 1e-9); // (3/20) of total width
    ck_assert_double_eq_tol(root->children[0]->h, 1.0, 1e-9); // Full height

    // Second child
    ck_assert_double_eq_tol(root->children[1]->x, 0.3, 1e-9);
    ck_assert_double_eq_tol(root->children[1]->y, 0.0, 1e-9);
    ck_assert_double_eq_tol(root->children[1]->w, 0.7, 1e-9); // Remaining width
    ck_assert_double_eq_tol(root->children[1]->h, 1.0, 1e-9); // Full height

    // Cleanup
    free(root->children[0]);
    free(root->children[1]);
    free(root);
}
END_TEST

// Create a suite and add the place test case
Suite *treemap_suite(void) {
    Suite *s = suite_create("TreeMap");

    // Add test case for place
    TCase *tc_place = tcase_create("Place");
    tcase_add_test(tc_place, test_place_WNES);

    suite_add_tcase(s, tc_place);
    return s;
}

// Main function to run the tests
int main(void) {
    int number_failed;
    Suite *s = treemap_suite();
    SRunner *sr = srunner_create(s);
    srunner_run_all(sr, CK_NORMAL);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);
    return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
