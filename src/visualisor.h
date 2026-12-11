#pragma once
#include "algorithms.h"

// Window settings
#define MINWIDTH 960.0
#define MINHEIGHT 540.0
#define WINDOWTITLE_NODE "Visualising nodes"
#define TARGET_FPS 3

// Drawing settings
#define NODE_RADIUS 2
#define NODE_COLOR GOLD
#define EDGE_COLOR BLUE

/*
 * Visualises nodes in a given array using raylib.
 * Runs in a loop until disturbed by user input.
 *
 * @param[in] node_t** nodes array of pointers to nodes.
 * @param[in] u64 size size of nodes-array
 */
void visualisenodes(node_t **nodes, u64 size);
