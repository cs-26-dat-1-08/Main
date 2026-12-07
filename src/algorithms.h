/*
    <one line to give the program's name and a brief idea of what it does.>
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


/* Ulusoy Split (Anas) */

// One required road. The tour is a list of these, in salting order.
struct tour_edge {
    nid_t start;   // vertex where salting starts
    nid_t end;     // vertex where salting ends
    long length;   // meters
    long salt;     // salt used
};

/*
 * Ulusoy Split cuts the tour into trips with the fewest total meters.
 * The truck refills at the depot between trips. The road order never changes.
 *
 * @param[in]  tour            required roads, in salting order
 * @param[in]  num_roads       number of roads in tour
 * @param[in]  salt_capacity   max salt per trip
 * @param[in]  depot_to_start  [i] = meters depot -> start of road i
 * @param[in]  end_to_depot    [i] = meters end of road i -> depot
 * @param[in]  gap_to_next     [i] = meters end of road i -> start of road i+1 (num_roads - 1 values)
 * @param[out] trip_start      [k] = first road of the last trip when k roads are done (num_roads + 1 places)
 * @return total meters, or -1 if no plan is possible
 */
long split(const struct tour_edge tour[], int num_roads, long salt_capacity,
           const long depot_to_start[], const long end_to_depot[], const long gap_to_next[],
           int trip_start[]);


//TODO:  fill splits 3 distance (depot_to_start, end_to_depot, gap_to_next) lists with Dijkstra paths (meters).
int fill_distances(const struct tour_edge tour[], int num_roads, nid_t depot,
                   long depot_to_start[], long end_to_depot[], long gap_to_next[]);

/*
 * @param[in]  tour        required roads, in salting order
 * @param[in]  trip_start  filled in by split()
 * @param[in]  num_roads   number of roads in tour
 */
void print_trips(const struct tour_edge tour[], const int trip_start[], int num_roads);