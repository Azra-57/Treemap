#include <check.h>
#include <stdlib.h>
#include "split.h"

START_TEST(test_split_binary) {
    DataElement data[] = {{3, "Ali"}, {5, "Bob"}, {4, "Cai"}, {2, "Dan"}, {6, "Eva"}};
    TreeNode *root = split_binary(data, 0, 4);
    ck_assert_ptr_nonnull(root);
    ck_assert_double_eq_tol(root->value, 20, 1e-9);
}
END_TEST

Suite *treemap_suite(void) {
    Suite *s = suite_create("TreeMap");
    TCase *tc_core = tcase_create("Core");
    tcase_add_test(tc_core, test_split_binary);
    suite_add_tcase(s, tc_core);
    return s;
}

int main(void) {
    int number_failed;
    Suite *s = treemap_suite();
    SRunner *sr = srunner_create(s);
    srunner_run_all(sr, CK_NORMAL);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);
    return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
