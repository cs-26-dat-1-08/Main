#include "mtest.h"
#include "osmlib.h"

#define MAXNODES 1000
#define MAXROADS 100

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

TEST_CASE(test_split_roads,
    node_t node1 = {.id = 1};
    node_t node2 = {.id = 2};
    node_t node3 = {.id = 3};
    node_t node4 = {.id = 4};
    node_t node5 = {.id = 5};
    node_t node6 = {.id = 6};
    node_t node7 = {.id = 7};

    static node_t *nodes[MAXNODES];
    for(int i = 0; i < MAXNODES; ++i){
      nodes[i] = calloc(1, sizeof(node_t));
      nodes[i]->connects = calloc(MAX_ROADS_IN_NODE, sizeof(road_t*)); // Maybe not needed?
    }
    // node_t *nodes[] = {&node1,&node2,&node3,&node4,&node5,&node6,&node7};
    u64 nodes_size = 7;

    nid_t nodeIds1[4] = {1,2,3,4};
    road_t road1 = {.id = 1, .nodeAmount = 4, .nodeIds = nodeIds1};

    nid_t nodeIds2[3] = {2,5,3};
    road_t road2 = {.id = 2, .nodeAmount = 3, .nodeIds = nodeIds2};

    nid_t nodeIds3[3] = {6,3,7};
    road_t road3 = {.id = 3, .nodeAmount = 3, .nodeIds = nodeIds3};

    nid_t nodeIds4[2] = {7,5};
    road_t road4 = {.id = 4, .nodeAmount = 2, .nodeIds = nodeIds4};

    static road_t *roads[MAXROADS];
    for(int i = 0; i < MAXROADS; ++i){
      roads[i] = calloc(1, sizeof(road_t));
    }
    roads[0] = &road1;
    roads[1] = &road2;
    roads[2] = &road3;
    roads[3] = &road4;
    u64 roads_size = 4;

    road_t *node1_connects[] = {&road1};
    node1.connects = node1_connects;
    node1.amountOfConnects = 1;

    road_t *node2_connects[] = {&road1,&road2};
    node2.connects = node2_connects;
    node2.amountOfConnects = 2;

    road_t *node3_connects[] = {&road1,&road2,&road3};
    node3.connects = node3_connects;
    node3.amountOfConnects = 3;

    road_t *node4_connects[] = {&road1};
    node4.connects = node4_connects;
    node4.amountOfConnects = 1;

    road_t *node5_connects[] = {&road2,&road4};
    node5.connects = node5_connects;
    node5.amountOfConnects = 2;

    road_t *node6_connects[] = {&road3};
    node6.connects = node6_connects;
    node6.amountOfConnects = 1;

    road_t *node7_connects[] = {&road3,&road4};
    node7.connects = node7_connects;
    node7.amountOfConnects = 2;

    split_roads(nodes, nodes_size, roads, &roads_size);

    fprintf(stderr, "total roads: %lu\n", roads_size);
    for (int i = 0; i < roads_size; i++) {
        fprintf(stderr, "road index: %d, id: %lu\n", i, roads[i]->id);
        for (int j = 0; j < roads[i]->nodeAmount; j++)
            fprintf(stderr, " node %lu\n", roads[i]->nodeIds[j]);
    }

    CHECK_EQ_INT(8, (int)roads_size);

    for(int i = 0; i < MAXNODES; ++i){
      free(nodes[i]->connects);
      free(nodes[i]);
    }
    for(int i = 0; i < MAXROADS; ++i){
      free(roads[i]->nodeIds);
      free(roads[i]);
    }
)
    
/* Registrér hver test case i MAIN_RUN_TESTS */
MAIN_RUN_TESTS(
    test_node_from_id,
    test_node_distance,
    test_find_length,
    test_split_roads,
)
