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
  node_t **depot_node = node_from_id(nodes, nodes_size, (u64)atoll(argb[2]));
  double max_salt = 200000.0;
  
  u64 heuristic_route_size;
  road_t **heuristic_route = salting_route(nodes, nodes_size, roads, roads_size, 1, *depot_node, max_salt, &heuristic_route_size);

  /* TODO: basic greedy algo */
  // u64 greedy_route_size = 
  // road_t **greedy_route = 

  /* Compare algorithms */
  double heuristic_route_length = total_length(heuristic_route, heuristic_route_size);
  // double greedy_route_length = total_length(greedy_route, greedy_route_size);
  double greedy_route_length = 1821903.0; // temp value

  fprintf(stdout, "Heuristic algorithm route total length: %.2lf (%.2lf%% of greedy)\n", heuristic_route_length, (heuristic_route_length/greedy_route_length)*100);
  fprintf(stdout, "Basic greedy algorithm route total length: %.2lf (%.2lf%% of heuristic)\n", greedy_route_length, (greedy_route_length/heuristic_route_length)*100);

  /* Visualises the nodes */
  // visualise_nodes(nodes, nodes_size);
  visualise_roads(nodes, nodes_size, heuristic_route, heuristic_route_size);

  

  /* Freeing up the mallocs */
  for(int i = 0; i < MAXNODES; ++i){
    free(nodes[i]->connects);
    free(nodes[i]);
  }
  for(int i = 0; i < MAXROADS; ++i){
    free(roads[i]->nodeIds);
    free(roads[i]);
  }

  free(heuristic_route);
  
  return 0;
}
