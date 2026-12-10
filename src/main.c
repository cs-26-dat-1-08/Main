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

#include "visualisor.h"
#include <stdio.h>
#include <stdlib.h>
#include "algorithms.h"

#define MAXNODES 2000000 /* In dataset: 1609300 */
#define MAXROADS 200000 /* In dataset: 32832 (With some filtering), becomes 159638 (after split) */

int main(int arga, char** argb){
  /*
   * The program receives arga amounts of arguments, including where the file is.
   * As the program is currently, you call it with a path to a file.
   */
  switch (arga){
    default:
      fprintf(stderr, "Usage: %s FILE.osm\n", argb[0]);
      return 1;
    case 2:
      // TODO: Input sanitasion, make sure argb[1] is a proper filepath.
      break;
  }

  /*
   * Declarations of the arrays of pointers to structs.
   */
  static node_t *nodes[MAXNODES];
  static road_t *roads[MAXROADS];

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
  setup(roads, nodes, argb[1]);

  /* TODO: Run algoritms */
  u64 nodes_count = 0;
  while (nodes_count < MAXNODES && nodes[nodes_count]->id != 0) nodes_count++;
  u64 roads_count = 0;
  while (roads_count < MAXROADS && roads[roads_count]->id != 0) roads_count++;

  node_t **path = NULL;
  u64 path_size = 0;

  node_t **s = node_from_id(nodes, nodes_count, roads[0]->nodeIds[0]);
  node_t **e = node_from_id(nodes, nodes_count, roads[roads_count / 2]->nodeIds[0]);

  if (s != NULL && e != NULL) {
    path = dijkstra(nodes, nodes_count, *s, *e, &path_size);
    if (path == NULL) printf("Ingen vej fundet\n");
    else printf("Vej med %lu noder\n", (unsigned long)path_size);
  }
  free(path);


  /* Visualises the nodes */
  visualisenodes(nodes, MAXNODES);

  

  /* Freeing up the mallocs */
  for(int i = 0; i < MAXNODES; ++i){
    free(nodes[i]->connects);
    free(nodes[i]);
  }
  for(int i = 0; i < MAXROADS; ++i){
    free(roads[i]->nodeIds);
    free(roads[i]);
  }
  return 0;
}
