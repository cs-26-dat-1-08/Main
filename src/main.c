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

#include "osmlib.h"
#include "algorithms.h"
#include "visualisor.h"

#define MAXNODES 2000000 /* In dataset: 1609300 */
#define MAXROADS 200000 /* In dataset: 32832 (With some filtering), becomes 159638 (after split) */

int main(int arga, char** argb){
  /*
   * The program receives arga amounts of arguments, including where the file is.
   * As the program is currently, you call it with a path to a file.
   */
  switch (arga){
    default:
      fprintf(stderr, "Usage: %s [FILE.osm] [Depot node ID]\n", argb[0]);
      return 1;
    case 3:
      // TODO: Input sanitasion, make sure argb[1] is a proper filepath.
      break;
  }

  /*
   * Declarations of the arrays of pointers to structs.
   */
  static node_t *nodes[MAXNODES];
  static road_t *roads[MAXROADS];

  u64 nodes_size;
  u64 roads_size;

  for(int i = 0; i < MAXNODES; ++i){
    nodes[i] = calloc(1, sizeof(node_t));
    if (nodes[i] == NULL) {
      fprintf(stderr, "Out of memory: node %d\n", i);
      return 1;
    }
    nodes[i]->connects = calloc(MAX_ROADS_IN_NODE, sizeof(road_t*));
    if (nodes[i]->connects == NULL) {
      fprintf(stderr, "Out of memory: connects %d\n", i);
      return 1;
    }
  }
  for(int i = 0; i < MAXROADS; ++i){
    roads[i] = calloc(1, sizeof(road_t));
    if (roads[i] == NULL) {
      fprintf(stderr, "Out of memory: road %d\n", i); return 1;
    }
    roads[i]->nodeIds = calloc(MAX_NODES_IN_ROAD, sizeof(nid_t));
    if (roads[i]->nodeIds == NULL) {
      fprintf(stderr, "Out of memory: nodeIds %d\n", i); return 1;
    }
  }

  /* Setting up the structs, check osmlib.c/h */  
  setup(nodes, &nodes_size, roads, &roads_size, argb[1]);

  /* Run algorithms */
  u64 route_size;
  node_t **depot_node = node_from_id(nodes, nodes_size, (u64)atoll(argb[2]));
  double max_salt = 200000.0;
  road_t **route = salting_route(nodes, nodes_size, roads, roads_size, 1, *depot_node, max_salt, &route_size);

  //fprintf(stderr, "Total route size: %lu\n", route_size);
  //for (int i = 0; i < route_size; i++) {
  //  fprintf(stderr, "%lu, ", route[i]->id);
  //}
  //fprintf(stderr,"\n");
  
  /* Basic greedy algorithm */
  double Q = 86000;  // salt capacity in meters of road
  double total = basic_greedy(nodes, nodes_size, roads, roads_size, *depot_node, Q);
  int class1 = 0;
  int salted = 0;
  double class1_length = 0;
  for (u64 i = 0; i < roads_size; i++) {
    if (roads[i]->prio == 1) {
      class1++;
      class1_length += roads[i]->length;
      if (roads[i]->is_salted == 1) {
        salted++;
      }
    }
  }
  printf("class 1 roads salted: %d of %d\n", salted, class1);
  printf("class 1 total length: %.1f m\n", class1_length);
  printf("total deadheading:    %.1f m\n", total - class1_length);
  printf("total route length:   %.1f m\n", total);

  /* TODO: compare algorithms */

  /* Visualises the nodes */
  // visualise_nodes(nodes, MAXNODES);
  visualise_roads(nodes, nodes_size, route, route_size);

  

  /* Freeing up the mallocs */
  for(int i = 0; i < MAXNODES; ++i){
    free(nodes[i]->connects);
    free(nodes[i]);
  }
  for(int i = 0; i < MAXROADS; ++i){
    free(roads[i]->nodeIds);
    free(roads[i]);
  }

  free(route);
  
  return 0;
}
