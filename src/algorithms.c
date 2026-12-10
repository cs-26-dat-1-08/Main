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

#include <stdio.h>
#include <stdlib.h>
#include "algorithms.h"

int is_subset_roads(road_t *subset_roads[], u64 subset_size, road_t *roads[], u64 size) {
  // iterate through each road in subset_roads
  for (int i = 0; i < subset_size; ++i) {
    // Try to binary search for the ID in the subset_road in the roads.
    road_t **hi = bsearch(&subset_roads[i], roads, size, sizeof(roads[0]), compareRoads);
    // If it could not find one, it is not a subset.
    if(hi == NULL) return 0;
  }
  // As it is not not a subset it must be a subset.
  return 1;
}

node_t **opposite_node(node_t *nodes[], u64 size, node_t current_node, road_t road) {
  nid_t start_node_id = road.nodeIds[0];
  nid_t end_node_id = road.nodeIds[road.nodeAmount-1];

  if (current_node.id == start_node_id) 
    return node_from_id(nodes, size, end_node_id);
  if (current_node.id == end_node_id)
    return node_from_id(nodes, size, start_node_id);
  
  fprintf(stderr, "Could not find opposite node of node with ID %lu on road with ID %lu\n", current_node.id, road.id);
  return NULL;
}



/**


 * Compare two greedy algorithms on the same map, for each salt capacity Q.
 * Both: salt only class 1 roads that fit the salt left, drive home by
 * Dijkstra to refill when nothing fits, and when everything is salted.
 *
 * Heuristic: Dijkstra finds the nearest fitting road by driving distance.
 * Naive:     salts a touching road if one fits otherwise drives one road at a
 *            time towards the nearest fitting road by air distance (coordinates)
 *            and use Dijkstra once if it drives in a loop.

 SETUP
//mark class 1 roads that are unreachable or longer than Q as skipped
current := depot
salt := Q
trips := 1

HEURISTIC USES DIJKSTRA
while unsalted class 1 roads remain:
 t := Dijkstra(current): nearest node touching a road that fits
 if no t:
  drive home by Dijkstra
  current := depot
  salt := Q
  trips := trips + 1
 else:
  drive to t
  salt that road
  current := other end of that road
  drive home by Dijkstra

NAIVE (BASIC GREEDY)
while unsalted class 1 roads remain:
 if a road that fits touches current:
  salt it
  current := other end of that road
  target := none
 else:
  if target = none:
   target := start of the fitting road closest to current by air
  if target = none:
   drive home by Dijkstra
   current := depot
   salt := Q
   trips := trips + 1
 else if steps > number of nodes:        // going in circles
   drive to target by Dijkstra
   current := target
   stuck := stuck + 1
 else:
  r := road at current whose far end is closest to target by air
  (no U-turn unless dead end)
  drive r
  current := far end of r
  drive home by Dijkstra
**/


// Evaluate algorithms and print the results
//void evaluate(nodes, nodes_size, roads, roads_size, depot, salt_capacities);
