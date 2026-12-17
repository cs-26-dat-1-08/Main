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
#include "osmlib.h"

/*
 * Returns wether the subset_roads array is a subset of the roads array.
 * 1 if it is a subset.
 * 0 if it is not a subset.
 *
 * @param[in] *road_t[] road_t-array of pre-malloc'ed pointers to roads
 * @param[in] u64 size of the subset_roads-array.
 * @param[in] *road_t[] road_t-array of pre-malloc'ed pointers to roads.
 * @param[in] u64 size of the roads-array.
 * @return int wether subset_roads is a subset of roads.
 */
int is_subset_roads(road_t *subset_roads[], u64 subset_size, road_t *roads[], u64 size);

/*
 * Returns a double-pointer to the node at the other end of the road.
 * current_node has to be one of the ending nodes of the road.
 *
 * @param[in] *node_t[] node_t-array of pre-malloc'ed pointers to nodes.
 * @param[in] u64 size of the node_t-array.
 * @param[in] road_t road connected to current_node.
 * @param[in] node_t node at one end of the road.
 * @return node_t** double-pointer to node opposite (other end) of the road.
 */
node_t **opposite_node(node_t *nodes[], u64 size, node_t current_node, road_t road);

/*
 * Appends roads with the given priority to prio_roads array.
 * 
 * @param[in] *road_t[] road_t-array of pre-malloc'ed pointers to roads.
 * @param[in] u64 size of the road_t-array.
 * @param[in,out] *road_t[] road_t array of pre-malloc'ed pointers to prioritized roads.
 * @param[in,out] u64 size of prioritized roads.
 * @param[in] u8 road priority to add to prioritized roads.
 */
void add_priority_roads(road_t *roads[], u64 roads_size, road_t *prio_roads[], u64 *prio_roads_size, u8 priority);

/*
 * Add dijkstra value to roads used in dijkstra route.
 *
 * @param[in] *node_t[] node_t-array of pre-malloc'ed pointers to nodes.
 * @param[in] u64 size of the node_t-array.
 * @param[in,out] *road_t[] road_t-array of pre-malloc'ed pointers to roads.
 * @param[in] u64 size of the road_t-array.
 * @param[in] node_t starting node for dijkstra.
 * @param[in] node_t ending node for dijkstra.
 */
void add_dijkstra_route(node_t *nodes[], u64 nodes_size, road_t *roads[], u64 roads_size, node_t *start_node, node_t *end_node, u64 *dijkstra_count);

/*
 * Returns a pointer-array of roads in the order of a salting route
 * covering all roads that have the given priorities.
 *
 * @param[in] *node_t[] node_t-array of pre-malloc'ed pointers to nodes.
 * @param[in] u64 size of the node_t-array.
 * @param[in] *road_t[] road_t-array of pre-malloc'ed pointers to roads.
 * @param[in] u64 size of the road_t-array.
 * @param[in] u8 priority of roads to salt.
 * @param[in] node_t pointer to node with salt depot (also used as starting point).
 * @param[in] double max salt capacity of salting vehicle.
 * @param[out] u64 size of returned route array.
 * @return *road_t[] road_t-array of malloc'ed pointers to roads.
 */
road_t **salting_route(node_t *nodes[], u64 nodes_size, road_t *roads[], u64 roads_size, u8 priority, node_t *depot_node, double max_salt, u64 *route_size);

/*
 * Returns a pointer-array of nodes as a route from the start_node to the end_node.
 * Ordered from start to end.
 *
 * @param[in] *node_t[] node_t-array of pre-malloc'ed pointers to nodes.
 * @param[in] u64 size of the node_t-array.
 * @param[in] *node_t pointer to start_node.
 * @param[in] *node_t pointer to end_node.
 * @param[out] u64 size of returned route array.
 * @return *node_t[] node_t-array of malloc'ed pointers to nodes.
 */
node_t **dijkstra(node_t *nodes[], u64 nodes_size, node_t *start_node, node_t *end_node, u64 *path_size);

/*
 * Returns a pointer-array of roads as a route from the start_node to the end_node.
 * Ordered from start to end.
 *
 * @param[in] *node_t[] node_t-array of pre-malloc'ed pointers to nodes.
 * @param[in] u64 size of the node_t-array.
 * @param[in] *node_t pointer to start_node.
 * @param[in] *node_t pointer to end_node.
 * @param[out] u64 size of returned route array.
 * @return *road_t[] road_t-array of malloc'ed pointers to roads.
 */
road_t **dijkstra_roads(node_t *nodes[], u64 nodes_size, node_t *start_node, node_t *end_node, u64 *path_size);

/*
 * Returns a pointer-array of roads in the order of a salting route
 * covering all roads that have the given priorities.
 * Uses only a basic greedy approach.
 *
 * @param[in] *node_t[] node_t-array of pre-malloc'ed pointers to nodes.
 * @param[in] u64 size of the node_t-array.
 * @param[in] *road_t[] road_t-array of pre-malloc'ed pointers to roads.
 * @param[in] u64 size of the road_t-array.
 * @param[in] u8 priority of roads to salt.
 * @param[in] node_t pointer to node with salt depot (also used as starting point).
 * @param[in] double max salt capacity of salting vehicle.
 * @param[out] u64 size of returned route array.
 * @return *road_t[] road_t-array of malloc'ed pointers to roads.
 */
road_t **basic_greedy(node_t *nodes[], u64 nodes_size, road_t *roads[], u64 roads_size, u8 priority, node_t *depot_node, double max_salt, u64 *route_size);
