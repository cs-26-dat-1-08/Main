#include "mtest.h"
#include "algorithms.h"

TEST_CASE(test_is_subset_roads,
    /* Arrange */
    road_t road1 = {.id = 1};
    road_t road2 = {.id = 2};
    road_t road3 = {.id = 3};
    road_t road4 = {.id = 4};
    road_t road5 = {.id = 5};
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

TEST_CASE(test_opposite_node,
    node_t node1 = {.id = 1};
    node_t node2 = {.id = 2};
    node_t node3 = {.id = 3};
    node_t node4 = {.id = 4};

    node_t *nodes[] = {&node1,&node2,&node3,&node4};

    nid_t nodeIds1[2] = {1,2};
    road_t road1 = {.id = 1, .nodeAmount = 2, .nodeIds = nodeIds1};

    nid_t nodeIds2[2] = {2,4};
    road_t road2 = {.id = 2, .nodeAmount = 2, .nodeIds = nodeIds2};

    nid_t nodeIds3[3] = {1,2,4};
    road_t road3 = {.id = 3, .nodeAmount = 3, .nodeIds = nodeIds3};

    nid_t nodeIds4[4] = {1,2,3,4};
    road_t road4 = {.id = 4, .nodeAmount = 4, .nodeIds = nodeIds4};

    node_t **testnode1 = opposite_node(nodes, 4, node1, road1);
    node_t **testnode2 = opposite_node(nodes, 4, node2, road2);
    node_t **testnode3 = opposite_node(nodes, 4, node4, road3);
    node_t **testnode4 = opposite_node(nodes, 4, node1, road4);
    // NULL, since node2 is not at the end of road4
    node_t **testnull = opposite_node(nodes, 4, node2, road4);

    CHECK((*testnode1)->id == 2, "opposite_node regular failed");
    CHECK((*testnode2)->id == 4, "opposite_node regular failed");
    CHECK((*testnode3)->id == 1, "opposite_node regular failed");
    CHECK((*testnode4)->id == 4, "opposite_node regular failed");
    CHECK(testnull == NULL, "node_from_id null failed");
)

TEST_CASE(test_split,
    /* Arrange */
    // Depot at vertex 0, then 4 roads in a row: 0-1-2-3-4.

    struct tour_edge tour[] = {{0,1,2,2}, {1,2,2,2}, {2,3,1,1}, {3,4,3,3}};
    long depot_to_start[] = {0, 2, 4, 5};
    long end_to_depot[] = {2, 4, 5, 2};
    long gap_to_next[] = {0, 0, 0};
    int trip_start[5];

    /* Act */
    long cost_normal = split(tour, 4, 5,   depot_to_start, end_to_depot, gap_to_next, trip_start);
    long cost_one_trip = split(tour, 4, 100, depot_to_start, end_to_depot, gap_to_next, trip_start);
    long cost_impossible = split(tour, 4, 1,   depot_to_start, end_to_depot, gap_to_next, trip_start);

    /* Assert */
    CHECK_EQ_INT(18, cost_normal);
    CHECK_EQ_INT(10, cost_one_trip);
    CHECK_EQ_INT(-1, cost_impossible);
)

/* Registrér hver test case i MAIN_RUN_TESTS */
MAIN_RUN_TESTS(
    test_is_subset_roads,
    test_opposite_node,
    test_split
)
