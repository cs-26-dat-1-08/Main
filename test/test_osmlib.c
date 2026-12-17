#include "mtest.h"
#include "osmlib.h"
#include "string.h"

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
    static node_t *nodes[MAXNODES];
    static road_t *roads[MAXROADS];
    for(int i = 0; i < MAXNODES; ++i){
        nodes[i] = calloc(1, sizeof(node_t));
        if (nodes[i] == NULL) { fprintf(stderr, "Out of memory: node %d\n", i); return 1; }
        nodes[i]->connects = calloc(MAX_ROADS_IN_NODE, sizeof(road_t*));
        if (nodes[i]->connects == NULL) { fprintf(stderr, "Out of memory: connects %d\n", i); return 1; }
    }
    
    for(int i = 0; i < MAXROADS; ++i){
        roads[i] = calloc(1, sizeof(road_t));
        if (roads[i] == NULL) { fprintf(stderr, "Out of memory: road %d\n", i); return 1; }
        roads[i]->nodeIds = calloc(MAX_NODES_IN_ROAD, sizeof(nid_t));
        if (roads[i]->nodeIds == NULL) { fprintf(stderr, "Out of memory: nodeIds %d\n", i); return 1; }
    }

    u64 nodes_size = 0;
    u64 roads_size = 0;
    
    char filepath[256] = TEST_RESOURCE_DIR;
    strcat(filepath, "/tiny.osm");
    setup(nodes, &nodes_size, roads, &roads_size, filepath);

    CHECK_EQ_INT(10, (int)roads_size);

    // road1 part 1
    CHECK_EQ_INT(2, (int)roads[0]->nodeAmount);
    CHECK_EQ_INT(1, (int)roads[0]->nodeIds[0]);
    CHECK_EQ_INT(2, (int)roads[0]->nodeIds[1]);
    CHECK_EQ_INT(1, (int)roads[0]->prio);
    CHECK_EQ_DOUBLE(303.5, roads[0]->length, 0.1);

    // road1 part 2
    CHECK_EQ_INT(2, (int)roads[5]->nodeAmount);
    CHECK_EQ_INT(3, (int)roads[5]->nodeIds[0]);
    CHECK_EQ_INT(4, (int)roads[5]->nodeIds[1]);
    CHECK_EQ_INT(1, (int)roads[5]->prio);
    CHECK_EQ_DOUBLE(303.5, roads[5]->length, 0.1);

    // road1 part 3
    CHECK_EQ_INT(2, (int)roads[6]->nodeAmount);
    CHECK_EQ_INT(2, (int)roads[6]->nodeIds[0]);
    CHECK_EQ_INT(3, (int)roads[6]->nodeIds[1]);
    CHECK_EQ_INT(1, (int)roads[6]->prio);
    CHECK_EQ_DOUBLE(303.5, roads[6]->length, 0.1);
    
    CHECK_EQ_INT(2, (int)roads[7]->nodeAmount);
    CHECK_EQ_INT(5, (int)roads[7]->nodeIds[0]);
    CHECK_EQ_INT(3, (int)roads[7]->nodeIds[1]);
    CHECK_EQ_INT(4, (int)roads[7]->prio);
    CHECK_EQ_DOUBLE(634.2, roads[7]->length, 0.1);
    
    CHECK_EQ_INT(2, (int)roads[9]->nodeAmount);
    CHECK_EQ_INT(8, (int)roads[9]->nodeIds[0]);
    CHECK_EQ_INT(4, (int)roads[9]->nodeIds[1]);
    CHECK_EQ_INT(2, (int)roads[9]->prio);

    // should be empty
    CHECK_EQ_INT(0, (int)roads[10]->nodeAmount);
    CHECK_EQ_INT(0, (int)roads[10]->nodeIds[0]);
    CHECK_EQ_INT(0, (int)roads[10]->nodeIds[1]);
    CHECK_EQ_INT(0, (int)roads[10]->prio);
    
    // check if node connects are updated
    CHECK_EQ_INT(1, (int)nodes[0]->amountOfConnects);
    CHECK_EQ_INT(3, (int)nodes[1]->amountOfConnects);
    CHECK_EQ_INT(5, (int)nodes[2]->amountOfConnects);
    CHECK_EQ_INT(2, (int)nodes[3]->amountOfConnects);
    CHECK_EQ_INT(3, (int)nodes[4]->amountOfConnects);
    CHECK_EQ_INT(2, (int)nodes[5]->amountOfConnects);
    CHECK_EQ_INT(2, (int)nodes[6]->amountOfConnects);

    CHECK_EQ_INT(3, (int)nodes[2]->connects[0]->id);
    CHECK_EQ_INT(6, (int)nodes[2]->connects[1]->id);
    CHECK_EQ_INT(7, (int)nodes[2]->connects[2]->id);
    CHECK_EQ_INT(8, (int)nodes[2]->connects[3]->id);
    CHECK_EQ_INT(9, (int)nodes[2]->connects[4]->id);
    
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
