#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include <CUnit/TestDB.h>
#include "intersection.h"
#include "records/records.h"
#include "tests/segments.h"

/*
 * CUnit method to test intersection method with no ROAD list supplied
 */
void test_empty_roads(void){
    Intersection out;
    Coordinates noInter = {
        noInter.lat = (double) SIZE_MAX,
        noInter.lon = (double) SIZE_MAX,
    };

    intersections(NULL, 0, RAIL, RAIL_COUNT, &out);
    // make out give a size

    // This probably could be changed to compare both structs
    // If it cannot be done, we can also just replace noInter.lat/lon with SIZE_MAX;
    // Issues with this is that other implementations need to compare with actual intersection counts
    // the test_known_intersection has 1 intersection point
    // CU_ASSERT_EQUAL("somehow get amount of elements in the struct",(double) SIZE_MAX)
    CU_ASSERT_EQUAL(out.point.lat,(double) SIZE_MAX);
    CU_ASSERT_EQUAL(out.point.lon,(double) SIZE_MAX);
    }

void test_known_intersection(void){

    Intersection out;

    intersections(ROADS,ROAD_COUNT,RAIL,RAIL_COUNT,&out);

    CU_ASSERT_NOT_EQUAL(out.point.lat,(double) SIZE_MAX);
    CU_ASSERT_NOT_EQUAL(out.point.lon,(double) SIZE_MAX);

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
