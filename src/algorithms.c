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
#include <float.h>
#include "algorithms.h"

#define MAX_SALT 2000000.0
#define MIN_SALT_MULT 0.1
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

road_t **salting_route(node_t *nodes[], u64 nodes_size, road_t *roads[], u64 roads_size, u8 priority, node_t *depot_node, double max_salt, u64 *route_size) {
  // start at depot node
  node_t *current_node = depot_node;
  double current_salt = max_salt;
  double minimum_salt = max_salt*MIN_SALT_MULT;
  
  u64 explored_roads_size = 0;
  road_t **explored_roads = (road_t**)calloc(roads_size, sizeof(road_t));
  if (explored_roads == NULL) { fprintf(stderr, "Out of memory.\n"); exit(EXIT_FAILURE); }

  u64 target_roads_size = 0;
  road_t **target_roads = (road_t**)calloc(roads_size, sizeof(road_t));
  if (target_roads == NULL) { fprintf(stderr, "Out of memory.\n"); exit(EXIT_FAILURE); }

  // set target_roads to roads with priority
  add_priority_roads(roads, roads_size, target_roads, &target_roads_size, priority);

  u64 dijkstra_count = 0;

  // while target_roads have not been salted or not at depot node
  while ( target_roads_size != 0 || current_node->id != depot_node->id )  {

    // only add new dijkstra route if not already on one
    if (dijkstra_count == 0) {
      // add route to depot if salt is low
      if (current_salt < minimum_salt) {
        add_dijkstra_route(nodes, nodes_size, roads, roads_size, current_node, depot_node, &dijkstra_count);
      }

      // check if current_node is not nearby prioritized roads then add route to them using add_dijkstra
      int nearby = 0;
      for (int i = 0; i < current_node->amountOfConnects; i++) {
        if (current_node->connects[i]->prio == priority) {
          nearby = 1;
          break;
        }
      }
      if (nearby == 0) {
        double distance = DBL_MAX;
        node_t *target_node;
        node_t *comp_node;
      
        // find nearest node by flight distance
        // check each node in all target roads
        for (int i = 0; i < target_roads_size; i++) {
          for (int j = 0; j < target_roads[i]->nodeAmount; j++) {
            comp_node = *node_from_id(nodes, nodes_size, target_roads[i]->nodeIds[j]);
            double comp_distance = node_distance(*current_node, *comp_node);
            if (distance > comp_distance) {
              distance = comp_distance;
              target_node = comp_node;
            }
          }
        }
        
        add_dijkstra_route(nodes, nodes_size, roads, roads_size, current_node, target_node, &dijkstra_count);
      }
    }

    // calculate scores and pick road with highest score
    i64 best_score = -1000000;
    road_t *current_road;
    road_t* next_road;
    for (int i = 0; i < current_node->amountOfConnects; i++) {
      current_road = current_node->connects[i];
      current_road->score = - (current_road->prio - priority) * PRIO_SCORE_MULT
                            - current_road->is_salted * SALTED_SCORE_MULT
                            + current_road->dijkstra * DIJKSTRA_SCORE_MULT;
      if (current_road->score > best_score) {
        best_score = current_road->score;
        next_road = current_road;
      }
    }

    // add road to explored roads
    explored_roads[explored_roads_size++] = next_road;
    
    // move to next node
    next_road->dijkstra = 0;
    next_road->is_salted += 1;
    current_node = *opposite_node(nodes, nodes_size, *current_node, *next_road);
    
    if (dijkstra_count > 0) dijkstra_count--;
    
    double salt_cost = next_road->length * SALT_COST_MULT;

    // check if road is a target
    // we can't binary search, as the roads are not ordered by id
    for (int i = 0; i < target_roads_size; i++) {
      if (next_road->id == target_roads[i]->id) {

        // break if not enough salt
        if (salt_cost > current_salt)
          break;

        // roads are only salted if they are targets
        current_salt -= salt_cost;

        // remove road from target roads
        for (int j = i; j < target_roads_size - 1; j++) {
          target_roads[j] = target_roads[j+1];
        }
        target_roads_size--;
        
        break;
      }
    }

    // route back to depot if done
    if (target_roads_size == 0) {
      add_dijkstra_route(nodes, nodes_size, roads, roads_size, current_node, depot_node, &dijkstra_count);
    }

    // refill salt if at depot
    if (current_node->id == depot_node->id) {
      current_salt = MAX_SALT;
    }

  }

  free(target_roads);

  *route_size = explored_roads_size;
  return explored_roads;
}

/*
 NAIVE (BASIC GREEDY)
 current := depot, salt := Q, steps := 0, target := none
 while unsalted class 1 roads remain:
  if a road that fits touches current:
   salt it, current := other end of that road
   steps := 0, target := none
  else:
   if target's road no longer fits:
    target := none
   if target = none:
    target := start of the fitting road closest to current by air
   if target = none:                       // nothing fits
    if salt = Q: stop                      // remaining roads longer than Q
    drive home greedily
    current := depot, salt := Q, steps := 0
   else:
    steps := steps + 1
    if steps > number of nodes:           // going in circles
     if Dijkstra reaches target: current := target
     else: mark target's road unreachable
     steps := 0, target := none
    else:
     r := road at current whose far end is closest to target by air
     (no U-turn unless dead end)
     drive r, current := far end of r
 drive home greedily
*/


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


// basic greedy algorithm

// Class 1, not salted and short enough for the salt left, with a 0.001 m buffer because doubles are not exact
static int fits(road_t *r, double salt) {
  return r->prio == 1 && r->is_salted == 0 && r->length <= salt + 0.001;
}

// The node at the other end of road r
static node_t *other_end(node_t *nodes[], u64 n, node_t *here, road_t *r) {
  return *opposite_node(nodes, n, *here, *r);
}

// Shortest way from a to b with dijkstra, adds the length to total, returns 0 if no way exists
static int drive(node_t *nodes[], u64 n, node_t *a, node_t *b, double *total) {
  if (a == b) {
    return 1;
  }
  u64 size = 0;
  node_t **path = dijkstra(nodes, n, a, b, &size);
  if (path == NULL) {
    return 0;
  }
  for (u64 i = 1; i < size; i++) {
    *total += node_distance(*path[i - 1], *path[i]);
  }
  free(path);
  return 1;
}

// Greedy rule of the algorithm, moves one road towards the target node
// by choosing the road whose end node is closest to the target by air
static node_t *step(node_t *nodes[], u64 n, node_t *here, node_t *target, road_t **came, double *total) {
  road_t *best_road = NULL;
  double best = INFINITY;
  for (u64 k = 0; k < here->amountOfConnects; k++) {
    road_t *c = here->connects[k];
    if (c == *came && here->amountOfConnects > 1) {
      continue;  // only turn back at a dead end
    }
    double d = node_distance(*other_end(nodes, n, here, c), *target);
    if (d < best) {
      best = d;
      best_road = c;
    }
  }
  *total += best_road->length;
  *came = best_road;
  return other_end(nodes, n, here, best_road);
}

//greedy back to depot, use dijkstra if stuck after n steps
static void drive_home(node_t *nodes[], u64 n, node_t *here, node_t *depot, double *total) {
  road_t *came = NULL;
  for (u64 steps = 0; here != depot; steps++) {
    if (steps > n) {
      drive(nodes, n, here, depot, total);
      return;
    }
    here = step(nodes, n, here, depot, &came, total);
  }
}

double basic_greedy(node_t *nodes[], u64 n, road_t *roads[], u64 rn, node_t *depot, double Q) {
  double total = 0;
  u64 left = 0;  // class 1 roads still to salt
  for (u64 i = 0; i < rn; i++) {
    roads[i]->is_salted = 0;
    if (roads[i]->prio == 1) {
      left++;
    }
  }
  node_t *here = depot;
  road_t *came = NULL;  // road we came from, so we do not turn back on it
  double salt = Q;
  u64 steps = 0;  // steps since we last salted
  node_t *target = NULL;   // node we drive towards, kept until reached
  road_t *target_road = NULL;  // road to salt next
  //printf("class 1 roads to salt: %llu\n", (unsigned long long)left); // progress print
  while (left > 0) {
    // 1. If a fitting road touches this node salt it
    road_t *r = NULL;
    for (u64 k = 0; k < here->amountOfConnects; k++) {
      if (fits(here->connects[k], salt)) {
        r = here->connects[k];
      }
    }
    if (r) {
      r->is_salted = 1;
      salt -= r->length;
      total += r->length;
      here = other_end(nodes, n, here, r);
      came = r;
      steps = 0;
      target = NULL; // reset target for a new search
      left--;
      //if (left % 100 == 0) {                      // progress print
      //  printf("roads left: %llu\n", (unsigned long long)left);
      //}
      continue;
    }

    // 2. Target is the start of the fitting road closest by air
    if (target_road != NULL && !fits(target_road, salt)) {
    }
    if (target == NULL) {  // search only when we have no target
      double best = INFINITY;
      for (u64 i = 0; i < rn; i++) {
        if (!fits(roads[i], salt)) {
          continue;
        }
        node_t *a = *node_from_id(nodes, n, roads[i]->nodeIds[0]);
        double d = node_distance(*here, *a);
        if (d < best) {
          best = d;
          target = a;
          target_road = roads[i];
        }
      }
    }

    // 3. If nothing fits drive home and refill
    if (target == NULL) {
      if (salt == Q) {
        break;  // roads left are longer than a full load
      }
      drive_home(nodes, n, here, depot, &total);
      here = depot;
      salt = Q;
      came = NULL;
      steps = 0;
      continue;
    }

    // Stuck after n steps (n = number of nodes), dijkstra to the target or skip if unreachable
    steps++;
    if (steps > n) {
     // printf("stuck, using dijkstra\n");    // progress print
      if (!drive(nodes, n, here, target, &total)) {
        target_road->is_salted = 2;  // 2 means unreachable so skip it
        left--;
      } else {
        here = target;
      }
      steps = 0;
      came = NULL;
      target = NULL; // pick a new target after dijkstra
      continue;
    }

    // One greedy step at a time from the current position towards the target
    here = step(nodes, n, here, target, &came, &total);
  }

  drive_home(nodes, n, here, depot, &total);  // all done so drive home
  return total;
}