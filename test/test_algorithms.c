#include "mtest.h"
#include "algorithms.h"
#include "string.h"

#define MAXNODES 1000
#define MAXROADS 100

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

    u64 nodes_count = 0;
    u64 roads_count = 0;
    
    char filepath[256] = TEST_RESOURCE_DIR;
    strcat(filepath, "/tiny.osm");
    setup(nodes, &nodes_count, roads, &roads_count, filepath);

    node_t **path = NULL;
    u64 path_size = 0;

    node_t **s = node_from_id(nodes, nodes_count, 5);
    node_t **e = node_from_id(nodes, nodes_count, 8);

    path = dijkstra(nodes, nodes_count, *s, *e, &path_size);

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

TEST_CASE(test_add_dijkstra_route,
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

    node_t **s = node_from_id(nodes, nodes_size, 5);
    node_t **e = node_from_id(nodes, nodes_size, 8);

    u64 dijkstra_count;
    add_dijkstra_route(nodes, nodes_size, roads, roads_size, *s, *e, &dijkstra_count);

    CHECK_EQ_INT(1, (int)roads[7]->dijkstra);
    CHECK_EQ_INT(1, (int)roads[5]->dijkstra);
    CHECK_EQ_INT(1, (int)roads[9]->dijkstra);

    CHECK_EQ_INT(0, (int)roads[0]->dijkstra);
    CHECK_EQ_INT(0, (int)roads[1]->dijkstra);
    CHECK_EQ_INT(0, (int)roads[2]->dijkstra);
    CHECK_EQ_INT(0, (int)roads[3]->dijkstra);
    CHECK_EQ_INT(0, (int)roads[4]->dijkstra);
    CHECK_EQ_INT(0, (int)roads[6]->dijkstra);
    CHECK_EQ_INT(0, (int)roads[8]->dijkstra);

    for(int i = 0; i < MAXNODES; ++i){
        free(nodes[i]->connects);
        free(nodes[i]);
    }
    for(int i = 0; i < MAXROADS; ++i){
        free(roads[i]->nodeIds);
        free(roads[i]);
    }
)

TEST_CASE(test_add_priority_roads,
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

    
    u64 prio1_roads_size = 0;
    road_t *prio1_roads[MAXROADS];
    u64 prio2_roads_size = 0;
    road_t *prio2_roads[MAXROADS];
    u64 prio3_roads_size = 0;
    road_t *prio3_roads[MAXROADS];
    u64 prio4_roads_size = 0;
    road_t *prio4_roads[MAXROADS];

    add_priority_roads(roads, roads_size, prio1_roads, &prio1_roads_size, (u8)1);
    add_priority_roads(roads, roads_size, prio2_roads, &prio2_roads_size, (u8)2);
    add_priority_roads(roads, roads_size, prio3_roads, &prio3_roads_size, (u8)3);
    add_priority_roads(roads, roads_size, prio4_roads, &prio4_roads_size, (u8)4);

    CHECK_EQ_INT(1, (int)prio1_roads[0]->id);
    CHECK_EQ_INT(3, (int)prio1_roads[1]->id);
    CHECK_EQ_INT(4, (int)prio1_roads[2]->id);
    CHECK_EQ_INT(6, (int)prio1_roads[3]->id);
    CHECK_EQ_INT(7, (int)prio1_roads[4]->id);
    CHECK_EQ_INT(9, (int)prio1_roads[5]->id);
    CHECK_EQ_INT(6, (int)prio1_roads_size);

    CHECK_EQ_INT(5, (int)prio2_roads[0]->id);
    CHECK_EQ_INT(10, (int)prio2_roads[1]->id);
    CHECK_EQ_INT(2, (int)prio2_roads_size);

    // Cannot check null pointers.
    // CHECK_EQ_INT(0, (int)prio3_roads[0]->id);
    // CHECK_EQ_INT(0, (int)prio3_roads[1]->id);
    // CHECK_EQ_INT(0, (int)prio3_roads[2]->id);
    // CHECK_EQ_INT(0, (int)prio3_roads[3]->id);
    // CHECK_EQ_INT(0, (int)prio3_roads[4]->id);
    // CHECK_EQ_INT(0, (int)prio3_roads[5]->id);
    // CHECK_EQ_INT(0, (int)prio3_roads_size);

    CHECK_EQ_INT(2, (int)prio4_roads[0]->id);
    CHECK_EQ_INT(8, (int)prio4_roads[1]->id);
    CHECK_EQ_INT(2, (int)prio4_roads_size);

    for(int i = 0; i < MAXNODES; ++i){
        free(nodes[i]->connects);
        free(nodes[i]);
    }
    for(int i = 0; i < MAXROADS; ++i){
        free(roads[i]->nodeIds);
        free(roads[i]);
    }
)

TEST_CASE(test_salting_route,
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

    u64 route_size;
    node_t **depot_node = node_from_id(nodes, nodes_size, 8);
    double max_salt = 2000.0;
    road_t **route = salting_route(nodes, nodes_size, roads, roads_size, 1, *depot_node, max_salt, &route_size);

    CHECK_EQ_INT(15, (int)route_size);
    CHECK_EQ_INT(5, (int)route[0]->id);
    CHECK_EQ_INT(3, (int)route[1]->id);
    CHECK_EQ_INT(6, (int)route[2]->id);
    CHECK_EQ_INT(10, (int)route[3]->id);
    CHECK_EQ_INT(10, (int)route[4]->id);
    CHECK_EQ_INT(6, (int)route[5]->id);
    CHECK_EQ_INT(7, (int)route[6]->id);
    CHECK_EQ_INT(1, (int)route[7]->id);
    CHECK_EQ_INT(1, (int)route[8]->id);
    CHECK_EQ_INT(7, (int)route[9]->id);
    CHECK_EQ_INT(9, (int)route[10]->id);
    CHECK_EQ_INT(4, (int)route[11]->id);
    CHECK_EQ_INT(8, (int)route[12]->id);
    CHECK_EQ_INT(6, (int)route[13]->id);
    CHECK_EQ_INT(10, (int)route[14]->id);

    free(route);

    for(int i = 0; i < MAXNODES; ++i){
        free(nodes[i]->connects);
        free(nodes[i]);
    }
    for(int i = 0; i < MAXROADS; ++i){
        free(roads[i]->nodeIds);
        free(roads[i]);
    }
)

TEST_CASE(test_basic_greedy,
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

    u64 route_size;
    node_t **depot_node = node_from_id(nodes, nodes_size, 8);
    double max_salt = 2000.0;
    road_t **route = basic_greedy(nodes, nodes_size, roads, roads_size, 1, *depot_node, max_salt, &route_size);

    CHECK_EQ_INT(16, (int)route_size);
    CHECK_EQ_INT(5, (int)route[0]->id);
    CHECK_EQ_INT(3, (int)route[1]->id);
    CHECK_EQ_INT(6, (int)route[2]->id);
    CHECK_EQ_INT(10, (int)route[3]->id);
    CHECK_EQ_INT(5, (int)route[4]->id);
    CHECK_EQ_INT(3, (int)route[5]->id);
    CHECK_EQ_INT(7, (int)route[6]->id);
    CHECK_EQ_INT(1, (int)route[7]->id);
    CHECK_EQ_INT(1, (int)route[8]->id);
    CHECK_EQ_INT(7, (int)route[9]->id);
    CHECK_EQ_INT(9, (int)route[10]->id);
    CHECK_EQ_INT(4, (int)route[11]->id);
    CHECK_EQ_INT(4, (int)route[12]->id);
    CHECK_EQ_INT(9, (int)route[13]->id);
    CHECK_EQ_INT(6, (int)route[14]->id);
    CHECK_EQ_INT(10, (int)route[15]->id);

    free(route);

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
    test_add_dijkstra_route,
    test_add_priority_roads,
    test_salting_route,
    test_basic_greedy,
)
