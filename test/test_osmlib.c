#include "mtest.h"
#include "osmlib.h"

TEST_CASE(test_node_from_id,
    /* Arrange */
    node_t node1 = {.id = 67};
    node_t node2 = {.id = 68};
    node_t node3 = {.id = 69};
    node_t node4 = {.id = 70};
    node_t node5 = {.id = 71};
    node_t node6 = {.id = 12631};
    node_t *nodes[6];
    nodes[0] = &node1;
    nodes[1] = &node2;
    nodes[2] = &node3;
    nodes[3] = &node4;
    nodes[4] = &node5;
    nodes[5] = &node6;

    /* Act */
    node_t **test1 = node_from_id(nodes, 6, 67);
    node_t **test2 = node_from_id(nodes, 6, 68);
    node_t **test3 = node_from_id(nodes, 6, 69);
    node_t **test4 = node_from_id(nodes, 6, 70);
    node_t **test5 = node_from_id(nodes, 6, 71);
    node_t **test6 = node_from_id(nodes, 6, 12631);
    node_t **testnull = node_from_id(nodes, 6, 5);

    /* Assert */
    CHECK((*test1)->id == 67, "node_from_id regular failed");
    CHECK((*test2)->id == 68, "node_from_id regular failed");
    CHECK((*test3)->id == 69, "node_from_id regular failed");
    CHECK((*test4)->id == 70, "node_from_id regular failed");
    CHECK((*test5)->id == 71, "node_from_id regular failed");
    CHECK((*test6)->id == 12631, "node_from_id regular failed");
    CHECK(testnull == NULL, "node_from_id null failed");
)

TEST_CASE(test_road_from_id,
    /* Arrange */
    road_t road1 = {.id = 67};
    road_t road2 = {.id = 68};
    road_t road3 = {.id = 69};
    road_t road4 = {.id = 70};
    road_t road5 = {.id = 71};
    road_t road6 = {.id = 12631};
    road_t *roads[6];
    roads[0] = &road1;
    roads[1] = &road2;
    roads[2] = &road3;
    roads[3] = &road4;
    roads[4] = &road5;
    roads[5] = &road6;

    /* Act */
    road_t **test1 = road_from_id(roads, 6, 67);
    road_t **test2 = road_from_id(roads, 6, 68);
    road_t **test3 = road_from_id(roads, 6, 69);
    road_t **test4 = road_from_id(roads, 6, 70);
    road_t **test5 = road_from_id(roads, 6, 71);
    road_t **test6 = road_from_id(roads, 6, 12631);
    road_t **testnull = road_from_id(roads, 6, 5);

    /* Assert */
    CHECK((*test1)->id == 67, "road_from_id regular failed");
    CHECK((*test2)->id == 68, "road_from_id regular failed");
    CHECK((*test3)->id == 69, "road_from_id regular failed");
    CHECK((*test4)->id == 70, "road_from_id regular failed");
    CHECK((*test5)->id == 71, "road_from_id regular failed");
    CHECK((*test6)->id == 12631, "road_from_id regular failed");
    CHECK(testnull == NULL, "road_from_id null failed");
)

TEST_CASE(test_node_distance,
    node_t node1 = {.latitude = 57.0308277, .longitude = 9.9555626};
    node_t node2 = {.latitude = 57.0452820, .longitude = 9.9244230};
    node_t node3 = {.latitude = 57.0480507, .longitude = 9.9219458};
    node_t node4 = {.latitude = 57.0480895, .longitude = 9.9207442};

    double testzero = node_distance(node1, node1);
    double testsome = node_distance(node3, node4);
    double testlong = node_distance(node1, node2);

    CHECK_EQ_DOUBLE(0.0, testzero, 0.01);
    CHECK_EQ_DOUBLE(73.0, testsome, 0.1);
    CHECK_EQ_DOUBLE(2482.9, testlong, 1.0);
)

TEST_CASE(test_find_length,
    node_t node1 = {.id = 1, .latitude = 57.0308277, .longitude = 9.9555626};
    node_t node2 = {.id = 2, .latitude = 57.0452820, .longitude = 9.9244230};
    node_t node3 = {.id = 3, .latitude = 57.0480507, .longitude = 9.9219458};
    node_t node4 = {.id = 4, .latitude = 57.0480895, .longitude = 9.9207442};

    node_t *nodes[] = {&node1,&node2,&node3,&node4};

    nid_t nodeIds1[2] = {1,2};
    road_t road1 = {.id = 1, .nodeAmount = 2, .nodeIds = nodeIds1};

    nid_t nodeIds2[2] = {2,4};
    road_t road2 = {.id = 2, .nodeAmount = 2, .nodeIds = nodeIds2};

    nid_t nodeIds3[3] = {1,2,4};
    road_t road3 = {.id = 3, .nodeAmount = 3, .nodeIds = nodeIds3};

    nid_t nodeIds4[4] = {1,2,3,4};
    road_t road4 = {.id = 4, .nodeAmount = 4, .nodeIds = nodeIds4};

    double testlength1 = find_length(nodes, 4, &road1);
    double testlength2 = find_length(nodes, 4, &road2);
    double testlength3 = find_length(nodes, 4, &road3);
    double testlength4 = find_length(nodes, 4, &road4);

    CHECK_EQ_DOUBLE(2482.9, testlength1, 0.1);
    CHECK_EQ_DOUBLE(384.1, testlength2, 0.1);
    CHECK_EQ_DOUBLE(2482.9+384.1, testlength3, 0.2);
    CHECK_EQ_DOUBLE(2899.0, testlength4, 0.1);
)

    
/* Registrér hver test case i MAIN_RUN_TESTS */
MAIN_RUN_TESTS(
    test_node_from_id,
    test_road_from_id,
    test_node_distance,
    test_find_length,
)
