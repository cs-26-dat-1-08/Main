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
#define NOT_REACHED 1000000000 // best_cost start value: 1 billion meters = 1 million km. No real route in Aalborg Øst is that long, so any real route is cheaper.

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



// Ulusoy Split: cut the tour into trips with the fewest total meters.
long split(const struct tour_edge tour[], int num_roads, long salt_capacity,
           const long depot_to_start[], const long end_to_depot[], const long gap_to_next[],
           int trip_start[]) {
  // best_cost[k] = cheapest total cost for the first k roads.
  long *best_cost = malloc((num_roads + 1) * sizeof(long));
  if (best_cost == NULL) return -1;

  // Start: 0 roads cost 0, the rest are not reached.
  best_cost[0] = 0; // Initialize to 0: no roads salted, so 0 meters so far.
  trip_start[0] = -1; // -1 = no trip. 0 can't be used, since it is road r0.
  for (int k = 1; k <= num_roads; k++) {
    best_cost[k] = NOT_REACHED;
    trip_start[k] = -1;
  }

  // Choose the first road of a trip.
  for (int first = 0; first < num_roads; first++) {
    if (best_cost[first] == NOT_REACHED) continue;

    long salt_used = 0;
    long trip_meters = 0;

    // Extend the trip one road at a time.
    for (int last = first; last < num_roads; last++) {
      // Stop if the truck runs out of salt.
      salt_used += tour[last].salt;
      if (salt_used > salt_capacity) break;

      // Add road meters, plus the gap before it.
      if (last == first) {
        trip_meters = tour[last].length;
      } else {
        trip_meters += gap_to_next[last - 1] + tour[last].length;
      }

      // Trip cost = out + salting + home.
      long trip_cost = depot_to_start[first] + trip_meters + end_to_depot[last];

      // If cheaper, save it.
      if (best_cost[first] + trip_cost < best_cost[last + 1]) {
        best_cost[last + 1] = best_cost[first] + trip_cost;
        trip_start[last + 1] = first;
      }
    }
  }

  // Return the total, or -1 if impossible.
  long total = best_cost[num_roads];
  free(best_cost);
  if (total == NOT_REACHED) return -1;
  return total;
}



// Print each trip, in driving order.
void print_trips(const struct tour_edge tour[], const int trip_start[], int num_roads) {
  // No plan, checkpoint was never reached
  if (num_roads > 0 && trip_start[num_roads] == -1) {
    printf("No plan possible\n");
    return;
  }

  // Reads backwords, collect where each trip ends.
  int *trip_end = malloc((num_roads + 1) * sizeof(int));
  if (trip_end == NULL) return;
  int num_trips = 0;
  int k = num_roads;
  while (k > 0) {
    trip_end[num_trips] = k;
    num_trips++;
    k = trip_start[k]; //hop to the checkpoint where this trip started
  }

  // Print forwards, the first trip was found last.
  int first = 0;
  for (int t = num_trips - 1; t >= 0; t--) {
    printf("Trip %d:", num_trips - t);
    for (int r = first; r < trip_end[t]; r++) {
      // long long since osm node id can be above 2 billion.
      printf(" r%d (%lld-%lld)", r, (long long)tour[r].start, (long long)tour[r].end);
    }
    printf("\n");
    first = trip_end[t];
  }
  free(trip_end);
}