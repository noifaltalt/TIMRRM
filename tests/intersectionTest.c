#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include <CUnit/TestDB.h>
#include "../inc/intersection.h"
#include "../inc/tests/segments.h"

void test_empty_roads(void){
    Intersection out;
    init(&out);
    intersections(NULL, 0, RAIL, RAIL_COUNT, &out);
    CU_ASSERT_EQUAL(out.size, 0);
    intersection_free(&out);
}

void test_known_intersection(void){
    Txsg road = { {0.0, 0.0}, {2.0, 2.0}};
    Txsg rail = { {0.0, 2.0}, {2.0, 0.0}};
    Intersection out;
    init(&out);
    intersect_two_segments(&road,&rail,&out);
    CU_ASSERT_EQUAL(out.size,1);
    intersection_free(&out);
}

int main(void){
    CU_initialize_registry();

    CU_pSuite suite = CU_add_suite("Intersections", NULL, NULL);
    CU_add_test(suite, "empty roads", test_empty_roads);
    CU_add_test(suite, "known intersection", test_known_intersection);

    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();
    CU_cleanup_registry();
    return CU_get_error();
}
