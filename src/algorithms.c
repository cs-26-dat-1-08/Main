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

#define MINIMUM_SALT 100.0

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

void add_priority_roads(road_t *roads[], u64 roads_size, road_t *prio_roads[], u64 *prio_roads_size, u8 priority) {
  for (int i = 0; i < roads_size; i++) {
    if (roads[i]->prio == priority) {
      prio_roads[*prio_roads_size] = roads[i];
      (*prio_roads_size)++;
    }
  }
}

void add_dijkstra(node_t *nodes[], u64 nodes_size, road_t **roads, u64 roads_size, node_t start_node, node_t end_node) {

  // find dijkstra path from start_node to end_node
  u64 dijkstra_roads_size = 0;
  road_t **dijkstra_roads = dijkstra(nodes, nodes_size, roads, roads_size, start_node, end_node, &dijkstra_roads_size);

  for (int i = 0; i < dijkstra_roads_size; i++) {
    // find corresponding road from dijkstra road
    road_t **match = bsearch(&dijkstra_roads[i], roads, roads_size, sizeof(roads[0]), compareRoads);
    
    if (match == NULL) {
      fprintf(stderr, "Could not find dijkstra road with ID: %lu\n", dijkstra_roads[i]->id);
      continue;
    }

    // add dijkstra score
    (*match)->dijkstra = 1;
  }
}

road_t **salting_route(node_t *nodes[], u64 nodes_size, road_t *roads[], u64 roads_size, u8 priorities[], u8 priorities_size, node_t *depot_node, double max_salt) {
  // start at depot node
  node_t *current_node = depot_node;
  u64 current_salt = max_salt;
  
  road_t **explored_roads = (road_t**)malloc(roads_size*sizeof(road_t));
  u64 explored_roads_size = 0;
  road_t **target_roads = (road_t**)malloc(roads_size*sizeof(road_t));
  u64 target_roads_size = 0;

  // set target_roads to roads with priority
  for (int i = 0; i < priorities_size; i++)
    add_priority_roads(roads, roads_size, target_roads, &target_roads_size, priorities[i]);

  int best_score;
  road_t *current_road;
  road_t *next_road;

  // while target_roads have not been salted
  while (is_subset_roads(target_roads, target_roads_size, explored_roads, explored_roads_size)) {

    // add route to depot if salt is low
    if (current_salt < MINIMUM_SALT) {
      add_dijkstra(nodes, nodes_size, roads, roads_size, *current_node, *depot_node);
    }

    // TODO: check if current_node is not nearby prioritized roads then add route to them using add_dijkstra

    // TODO: caluclate scores and pick road with highest score
    // best_score = 0;
    // for (int i = 0; i < current_node.amountOfConnects; i++) {
    //   current_road = road_from_id(current_node->connects[i]);
    //   current_road->score = 1/current_road->prio * 50 + current_road->is_salted * -100 + current_road->dijkstra * 10000;
    //   if (current_road->score > best_score) {
    //     best_score = current_road->score;
    //     next_road = current_road;
    //   }
    // }
    
    // move to next node
    next_road->dijkstra = 0;
    next_road->is_salted += 1;
    current_salt -= next_road->length;
    explored_roads[explored_roads_size] = next_road;
    explored_roads_size++;
    current_node = *opposite_node(nodes, nodes_size, *current_node, *next_road);

    // refill salt if at depot
    if (current_node->id == depot_node->id) {
      current_salt = max_salt;
    }

  }
  
  return explored_roads;
}

road_t **dijkstra(node_t *nodes[], u64 nodes_size, road_t *roads[], u64 roads_size, node_t start_node, node_t end_node, u64 *dijkstra_size) {
  return NULL;
}
