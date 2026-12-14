#include "mtest.h"
#include "algorithms.h"

#define MAXNODES 1000
#define MAXROADS 100

/* TEST_RESOURCE_DIR is the test directory, ie: "/{...}/{...}/{...}/test", so files can be found by having a string like:

char filepath = TEST_RESOURCE_DIR;
#include "string.h"
strcat(filepath, "/tiny.osm") # If file is in /test/tiny.osm
strcat(filepath, "/../tiny.osm") # If file is in /tiny.osm
*/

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

TEST_CASE(test_dijkstra,
    static node_t *nodes[MAXNODES];
    static road_t *roads[MAXROADS];
    for(int i = 0; i < MAXNODES; ++i){
        nodes[i] = calloc(1, sizeof(node_t));
        if (nodes[i] == NULL) {
            fprintf(stderr, "Out of memory: node %d\n", i);
            return 1;
        }
        nodes[i]->connects = calloc(MAX_ROADS_IN_NODE, sizeof(road_t*));
        if (nodes[i]->connects == NULL) {
            fprintf(stderr, "Out of memory: connects %d\n", i);
            return 1;
        }
    }
    for(int i = 0; i < MAXROADS; ++i){
        roads[i] = calloc(1, sizeof(road_t));
        if (roads[i] == NULL) {
            fprintf(stderr, "Out of memory: road %d\n", i); return 1;
        }
        roads[i]->nodeIds = calloc(MAX_NODES_IN_ROAD, sizeof(nid_t));
        if (roads[i]->nodeIds == NULL) {
            fprintf(stderr, "Out of memory: nodeIds %d\n", i); return 1;
        }
    }

    char filename[] = "../../tiny.osm";
    setup(roads, nodes, filename);
    u64 nodes_count = 0;
    while (nodes_count < MAXNODES && nodes[nodes_count]->id != 0) nodes_count++;
    u64 roads_count = 0;
    while (roads_count < MAXROADS && roads[roads_count]->id != 0) roads_count++;

    node_t **path = NULL;
    u64 path_size = 0;

    node_t **s = node_from_id(nodes, nodes_count, 5);
    node_t **e = node_from_id(nodes, nodes_count, 8);

    path = dijkstra(nodes, nodes_count, *s, *e, &path_size);

    // fprintf(stderr,"Dijkstra path:\n");
    // for (u64 i = 0; i < path_size; i++) {
    //     fprintf(stderr,"index: %lu, node id: %lu", i, path[i]->id);
    //     for (u64 j = 0; j < path[i]->amountOfConnects; j++) {
    //         fprintf(stderr,", connect %lu: %lu", j, path[i]->connects[j]->id);
    //     }
    //     fprintf(stderr,"\n");
    // }

    CHECK_EQ_INT(5, (int)path[0]->id);
    CHECK_EQ_INT(3, (int)path[1]->id);
    CHECK_EQ_INT(4, (int)path[2]->id);
    CHECK_EQ_INT(8, (int)path[3]->id);

    free(path);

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
    test_is_subset_roads,
    test_opposite_node,
    test_dijkstra,
)
