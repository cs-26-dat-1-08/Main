/*
    A program for finding paths for road salting algorithmically in Aalborg Municipiality
    Copyright (C) 2026
      Anas Ahmed Yusuf
      Asger Peter Fuglsbjerg
      Jonatan Bjørn Rasmussen
      Magnus Hjortshøj Jørgensen
      Nikolaj Frederik Faurboe Horn

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU Affero General Public License as published
    by the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU Affero General Public License for more details.

    You should have received a copy of the GNU Affero General Public License
    along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#pragma once
#include <stdint.h>
#include <sys/types.h>

// Max var 19 i aalborg datasæt.
#define MAX_ROADS_IN_NODE 32
// Max var 232 i aalborg datasæt.
#define MAX_NODES_IN_ROAD 256

struct road; // Forward declaration

/*
 * typedefs that make it much easier to control the int types.
 */
typedef uint_fast8_t u8;
typedef uint_fast32_t u32;
typedef uint_fast64_t u64;
typedef int_fast32_t i32;
typedef int_fast64_t i64;
typedef i64 nid_t; // Defines the type for the ids.

/*
 * Struct that has all of the necesaary information about a node.
 */
typedef struct node {
  nid_t id;
  struct road **connects;
  u64 amountOfConnects;
  double latitude, longitude;
} node_t;

/*
 * Struct that has all of the necesaary information about a road.
 */
typedef struct road {
  nid_t id;
  u8 traversal_count, dijkstra;
  i64 score;
  u8 prio;
  u64 nodeAmount;
  nid_t *nodeIds; // NOTE: Ints, so you have to use node_from_id to get the node struct
  double length;
} road_t;

/*
 * Sets up the struct pointer arrays roads and nodes
 *
 * @param[out] *node_t[] node_t-array of pre-malloc'ed pointers to nodes.
 * @param[out] u64 size of the node_t-array.
 * @param[out] *road_t[] road_t-array of pre-malloc'ed pointers to roads.
 * @param[out] u64 size of the road_t-array.
 * @param[in] *char char-array (String) to a .osm file that is read from.
 */
void setup(node_t *nodes[], u64 *nodes_size, road_t *roads[], u64 *roads_size, char *filename);

/*
 * Finds the distance between two nodes
 *
 * @param[in] node1 a node
 * @param[in] node2 a node
 * @return double distance between the inputted nodes
 */
double node_distance(node_t node1, node_t node2);

/*
 * Finds the total distance between all nodes in a given road.
 * Can be regarded as the length of the road.
 * Note: road is not written to.
 *
 * @param[in] *node_t[] node_t-array of pre-malloc'ed pointers to the domain of nodes.
 * @param[in] u64 size of the node_t-array.
 * @param[in] road_t* pointer to the road being evaluated.
 * @return double length of the road.
 */
double find_length(node_t *nodes[], u64 size, road_t* road);

/*
 * Returns a double-pointer to a node from a id.
 * Returns a NULL pointer if the node cannot be found.
 *
 * @param[in] *node_t[] node_t-array of pre-malloc'ed pointers to the domain of nodes.
 * @param[in] u64 size of the node_t-array.
 * @param[in] nid_t id of the node to be found.
 * @return node_t** pointer to pointer of the found node.
 */
node_t **node_from_id(node_t *nodes[], u64 size, nid_t id);

/*
 * bsearch and qsort comparison functions for road IDs.
 * When used in qsort, makes a list sorted from least to largest.
 *
 * @param[in] **road_t a
 * @param[in] **road_t b
 * @return int -1 if aid < bid, 0 if aid == bid, 1 if aid > bid
 */
int compareRoads(const void *a, const void *b);

/*
 * bsearch and qsort comparison functions for node IDs.
 * When used in qsort, makes a list sorted from least to largest.
 *
 * @param[in] **node_t a
 * @param[in] **node_t b
 * @return int -1 if aid < bid, 0 if aid == bid, 1 if aid > bid
 */
int compareNodes(const void *a, const void *b);

/*
 * Calculates the total length of a array of road-pointers.
 *
 * @param[in] road_t** *roads[] the array of road-pointers to be evaluated.
 * @param[in] u64 size the length of the array.
 * @return double length of all the roads combined.
 */
double total_length(road_t *roads[], u64 size);

/*
 * Split roads by each intersection.
 * This makes each road only have 2 nodes (start and end).
 * New roads are added with the highest current id + 1.
 *
 * @param[in,out] *node_t[] node_t-array of pre-malloc'ed pointers to nodes.
 * @param[in] u64 size of the node_t-array.
 * @param[in,out] *road_t[] road_t-array of pre-malloc'ed pointers to roads.
 * @param[in,out] u64 size of the road_t-array.
 */
void split_roads(node_t *nodes[], u64 nodes_size, road_t *roads[], u64 *roads_size);
