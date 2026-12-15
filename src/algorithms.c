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

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include "algorithms.h"

#define MAX_SALT 2000.0
#define MINIMUM_SALT MAX_SALT/10
#define PRIO_SCORE_MULT 50
#define SALTED_SCORE_MULT 100
#define DIJKSTRA_SCORE_MULT 10000
#define SALT_COST_MULT 1

int is_subset_roads(road_t *subset_roads[], u64 subset_size, road_t *roads[], u64 size) {
  int is_subset = 1;
  
  // the road array is not guaranteed to be sorted, so a copy is made to avoid changing the order
  road_t **sorted_roads = (road_t**)calloc(size,sizeof(road_t*));
  for (int i = 0; i < size; i++) {
    sorted_roads[i] = roads[i];
  }
  qsort(sorted_roads, size, sizeof(sorted_roads[0]), compareRoads);

  // iterate through each road in subset_roads
  for (int i = 0; i < subset_size; ++i) {
    // Try to binary search for the ID in the subset_road in the roads.
    road_t **hi = bsearch(&subset_roads[i], sorted_roads, size, sizeof(sorted_roads[0]), compareRoads);
    // If it could not find one, it is not a subset.
    if(hi == NULL) is_subset = 0;
  }

  free(sorted_roads);
  
  // As it is not not a subset it must be a subset.
  return is_subset;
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


void add_priority_roads(road_t *roads[], u64 roads_size, road_t *prio_roads[], u64 *prio_roads_size, u8 priority) {
  for (int i = 0; i < roads_size; i++) {
    if (roads[i]->prio == priority) {
      prio_roads[*prio_roads_size] = roads[i];
      (*prio_roads_size)++;
    }
  }
}

void add_dijkstra_route(node_t *nodes[], u64 nodes_size, road_t *roads[], u64 roads_size, node_t *start_node, node_t *end_node, u64 *dijkstra_count) {

  u64 route_size;
  road_t **route = dijkstra_roads(nodes, nodes_size, start_node, end_node, &route_size);

  for (int i = 0; i < route_size; i++) {
    // find corresponding road from dijkstra road
    road_t **match = bsearch(&route[i], roads, roads_size, sizeof(roads[0]), compareRoads);
    
    if (match == NULL) {
      fprintf(stderr, "Could not find dijkstra road with ID: %lu\n", route[i]->id);
      continue;
    }

    // add dijkstra score
    (*match)->dijkstra = 1;
  }

  *dijkstra_count = route_size;

  free(route);
}

road_t **salting_route(node_t *nodes[], u64 nodes_size, road_t *roads[], u64 roads_size, u8 priority, node_t *depot_node, u64 *route_size) {
  // start at depot node
  node_t *current_node = depot_node;
  double current_salt = MAX_SALT;
  
  u64 explored_roads_size = 0;
  road_t **explored_roads = (road_t**)calloc(roads_size, sizeof(road_t));
  if (explored_roads == NULL) { fprintf(stderr, "Out of memory.\n"); exit(EXIT_FAILURE); }

  u64 target_roads_size = 0;
  road_t **target_roads = (road_t**)calloc(roads_size, sizeof(road_t));
  if (target_roads == NULL) { fprintf(stderr, "Out of memory.\n"); exit(EXIT_FAILURE); }

  // set target_roads to roads with priority
  add_priority_roads(roads, roads_size, target_roads, &target_roads_size, priority);

  i64 best_score;
  road_t *current_road;
  road_t *next_road;
  int nearby;
  u64 dijkstra_count = 0;
  double distance;
  node_t *target_node;

  fprintf(stderr, "Target_roads: ");
  for (int i = 0; i < target_roads_size; i++) {
    fprintf(stderr, "%lu, ", target_roads[i]->id);
  }
  fprintf(stderr,"\n");

  // while target_roads have not been salted
  while (target_roads_size != 0) {

    // only add new dijkstra route if not on one
    if (dijkstra_count == 0) {
      // add route to depot if salt is low
      if (current_salt < MINIMUM_SALT) {
        fprintf(stderr,"salt low, adding dijkstra\n");
        add_dijkstra_route(nodes, nodes_size, roads, roads_size, current_node, depot_node, &dijkstra_count);
      }

      // check if current_node is not nearby prioritized roads then add route to them using add_dijkstra
      nearby = 0;
      for (int i = 0; i < current_node->amountOfConnects; i++) {
        if (current_node->connects[i]->prio == priority) {
          nearby = 1;
          break;
        }
      }
      if (nearby == 0) {
        fprintf(stderr, "not nearby, adding dijkstra\n");
        distance = 0.0;
      
        // find nearest node by flight distance
        for (int i = 0; i < target_roads_size; i++) {
          // check for both nodes
          for (int j = 0; j < target_roads[i]->nodeAmount; j++) {
            target_node = *node_from_id(nodes, nodes_size, target_roads[i]->nodeIds[j]);
            if (distance > node_distance(*current_node, *target_node))
              distance = node_distance(*current_node, *target_node);
          }
        }
        
        add_dijkstra_route(nodes, nodes_size, roads, roads_size, current_node, target_node, &dijkstra_count);
      }
    }

    // calculate scores and pick road with highest score
    best_score = -100000;
    for (int i = 0; i < current_node->amountOfConnects; i++) {
      current_road = current_node->connects[i];
      current_road->score = - (current_road->prio-priority) * PRIO_SCORE_MULT
                            - current_road->is_salted * SALTED_SCORE_MULT
                            + current_road->dijkstra * DIJKSTRA_SCORE_MULT;
      if (current_road->score > best_score) {
        best_score = current_road->score;
        next_road = current_road;
      }
    }
    fprintf(stderr, "\nCurrent_node: %lu\n", current_node->id);
    fprintf(stderr, "Choosing road %lu with score %ld\n", next_road->id, next_road->score);
    fprintf(stderr, "  prio: %ld\n", (i64)(next_road->prio-priority) * PRIO_SCORE_MULT);
    fprintf(stderr, "  is_salted: %ld\n", (i64)next_road->is_salted * SALTED_SCORE_MULT);
    fprintf(stderr, "  dijkstra: %ld\n", (i64)next_road->dijkstra * DIJKSTRA_SCORE_MULT);
    fprintf(stderr, "  (length): %lf\n", next_road->length);
    fprintf(stderr, "  (cur.salt): %lf\n", current_salt);

    
    fprintf(stderr, "from %lu ", current_node->id);
    // move to next node
    next_road->dijkstra = 0;
    next_road->is_salted += 1;
    current_salt -= next_road->length * SALT_COST_MULT;
    explored_roads[explored_roads_size++] = next_road;
    current_node = *opposite_node(nodes, nodes_size, *current_node, *next_road);
    if (dijkstra_count > 0) dijkstra_count--;
    fprintf(stderr, "to %lu \n", current_node->id);
    // TODO: add is_salting stuff

    // check if road is a target and remove it
    // we can't binary search, as the roads are not numerically ordered
    for (int i = 0; i < target_roads_size; i++) {
      if (next_road->id == target_roads[i]->id) {
        for (int j = i; j < target_roads_size - 1; j++) {
          target_roads[j] = target_roads[j+1];
        }
        target_roads_size--;
        break;
      }
    }

    // refill salt if at depot
    if (current_node->id == depot_node->id) {
      current_salt = MAX_SALT;
    }

    fprintf(stderr, "Explored_roads: ");
    for (int i = 0; i < explored_roads_size; i++) {
      fprintf(stderr, "%lu, ", explored_roads[i]->id);
    }
    fprintf(stderr,"\n");

  }

  free(target_roads);

  *route_size = explored_roads_size;
  return explored_roads;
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


node_t **dijkstra(node_t *nodes[], u64 nodes_size, node_t *start_node, node_t *end_node, u64 *path_size) {
  *path_size = 0;

  // hjælpe arrays
  double *distance = malloc(nodes_size * sizeof(double)); // korteste kendte afstand fra start
  bool *visited = calloc(nodes_size, sizeof(bool)); // hvis true er vi færdige med noden calloc er false automatisk
  u64 *previous = malloc(nodes_size * sizeof(u64)); // noden vi kom fra
  u64 *to_check = malloc(nodes_size * sizeof(u64)); // noder vi har fundet en vej til, men ikke er færdige med
  u64 to_check_count = 0;

  // Sætter alle afstande til INFINITY, og finder start- og slutnodens plads i nodes[]
  u64 start_index = nodes_size; // nodes_size fordi array starter fra 0, og den kan derfor aldrig få denne værdi
  u64 end_index = nodes_size;
  for (u64 i = 0; i < nodes_size; i++) {
    distance[i] = INFINITY;
    previous[i] = nodes_size;
    if (nodes[i] == start_node) start_index = i;
    if (nodes[i] == end_node) end_index = i;
  }

  // Start afstand er 0, og startnoden er den eneste at undersøge
  if (start_index != nodes_size && end_index != nodes_size) {
    distance[start_index] = 0.0;
    to_check[to_check_count] = start_index; // startnode lægges ind i listen over nodes der skal undersøges
    to_check_count++; // fordi der nu er en node skal den stige med 1
  }

  while (to_check_count > 0) {
    // Finder den node, der er tættest på start
    u64 best = 0; // placering i listen
    for (u64 i = 1; i < to_check_count; i++) {
      if (distance[to_check[i]] < distance[to_check[best]]) best = i;
    }
    u64 current = to_check[best];

    // Tager den ud af listen, og markere den som færdig
    to_check_count--;
    to_check[best] = to_check[to_check_count];
    visited[current] = true;

    // Er det slutnoden så break
    if (current == end_index) break;

    // Går igennem vejene gennem noden, og finder nodens naboer på hver vej
    for (u64 r = 0; r < nodes[current]->amountOfConnects; r++) {
      road_t *road = nodes[current]->connects[r];

      for (u64 p = 0; p < road->nodeAmount; p++) {
        if (road->nodeIds[p] != nodes[current]->id) continue; // finder der hvor noden er på listen

        // Naboerne er noden før og noden efter på vejen
        nid_t neighbour_ids[2];
        int neighbour_count = 0;
        if (p > 0) neighbour_ids[neighbour_count++] = road->nodeIds[p - 1];
        if (p + 1 < road->nodeAmount) neighbour_ids[neighbour_count++] = road->nodeIds[p + 1];

        // Hvis det er kortere at nå naboen via denne node så opdateres afstanden
        // Her findes naboens placering i nodes[], og findes den ikke springer vi over
        for (int n = 0; n < neighbour_count; n++) {
          node_t **neighbour_slot = node_from_id(nodes, nodes_size, neighbour_ids[n]);
          if (neighbour_slot == NULL) continue;
          u64 neighbour = (u64)(neighbour_slot - nodes);
          if (visited[neighbour]) continue; // springer over færdig node

          double new_distance = distance[current] + node_distance(*nodes[current], *nodes[neighbour]);

          // er den nye afstand kortere, så opdatgeres
          if (new_distance < distance[neighbour]) {
            if (distance[neighbour] == INFINITY) {   // første gang naboen nås
              to_check[to_check_count] = neighbour;
              to_check_count++;
            }
            distance[neighbour] = new_distance;
            previous[neighbour] = current;
          }
        }
      }
    }
  }

  // går baglæns fra slutnoden til startnoden via previous
  node_t **path = NULL;
  if (end_index != nodes_size && visited[end_index]) {
    u64 length = 0;
    for (u64 i = end_index; i != nodes_size; i = previous[i]) length++;

    path = malloc(length * sizeof(node_t *));
    u64 position = length;
    for (u64 i = end_index; i != nodes_size; i = previous[i]) {
      position--;
      path[position] = nodes[i];   // fyldes bagfra så startnoden ender forrest
    }
    *path_size = length;
  }

  free(distance);
  free(visited);
  free(previous);
  free(to_check);
  return path;
}

road_t **dijkstra_roads(node_t *nodes[], u64 nodes_size, node_t *start_node, node_t *end_node, u64 *path_size) {

  // find dijkstra path from start_node to end_node
  u64 dijkstra_nodes_size = 0;
  node_t **dijkstra_nodes = dijkstra(nodes, nodes_size, start_node, end_node, &dijkstra_nodes_size);

  // get roads from dijkstra nodes
  u64 dijkstra_roads_size = dijkstra_nodes_size-1;
  u64 dijkstra_roads_index = 0;
  road_t **dijkstra_roads = (road_t**)calloc(dijkstra_roads_size, sizeof(road_t*));
  node_t *other_node;
  for (u64 i = 0; i < dijkstra_roads_size; i++) {
    for (u64 j = 0; j < dijkstra_nodes[i]->amountOfConnects; j++) {
      // get the opposite node of the current road
      other_node = *opposite_node(nodes, nodes_size, *dijkstra_nodes[i], *dijkstra_nodes[i]->connects[j]);
      // check if the opposite node is the next in dijkstra route
      if (other_node->id == dijkstra_nodes[i+1]->id) {
        // therfore this must be the next road
        dijkstra_roads[dijkstra_roads_index++] = dijkstra_nodes[i]->connects[j];
        break;
      }
    }
  }

  *path_size = dijkstra_roads_size;

  free(dijkstra_nodes);
  return dijkstra_roads;
}
