#include "mtest.h"
#include "algorithms.h"

TEST_CASE(test_is_subset_roads,
    /* Arrange */
    road_t road1, road2, road3, road4, road5;
    road_t *roads12[] = {&road1, &road2};
    road_t *roads23[] = {&road2, &road3};
    road_t *roads45[] = {&road4, &road5};
    road_t *roads123[] = {&road1, &road2, &road3};
    road_t *roads12345[] = {&road1, &road2, &road3, &road4, &road5};
    road_t *roads235[] = {&road2, &road3, &road5};

    /* Act */
    int test_12_123 = is_subset_roads(roads12, 2, roads123, 3);
    int test_23_123 = is_subset_roads(roads23, 2, roads123, 3);
    int test_45_12345 = is_subset_roads(roads45, 2, roads12345, 5);
    int test_23_235 = is_subset_roads(roads23, 2, roads235, 3);
    
    int test_45_235 = is_subset_roads(roads45, 2, roads235, 3);
    int test_12345_123 = is_subset_roads(roads12345, 5, roads123, 3);
    int test_123_235 = is_subset_roads(roads123, 3, roads235, 3);
    int test_12_23 = is_subset_roads(roads12, 2, roads23, 2);

    /* Assert */
    CHECK_EQ_INT(1,test_12_123);
    CHECK_EQ_INT(1,test_23_123);
    CHECK_EQ_INT(1,test_45_12345);
    CHECK_EQ_INT(1,test_23_235);
    CHECK_EQ_INT(0,test_45_235);
    CHECK_EQ_INT(0,test_12345_123);
    CHECK_EQ_INT(0,test_123_235);
    CHECK_EQ_INT(0,test_12_23);
)

/* Registrér hver test case i MAIN_RUN_TESTS */
MAIN_RUN_TESTS(
    test_is_subset_roads,
)
