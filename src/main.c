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
    nodes[i]->connects = calloc(MAX_ROADS_IN_NODE, sizeof(road_t*)); // Maybe not needed?
  }
  for(int i = 0; i < MAXROADS; ++i){
    roads[i] = calloc(1, sizeof(road_t));
    roads[i]->nodeIds = calloc(MAX_NODES_IN_ROAD, sizeof(nid_t));
  }

  /* Setting up the structs, check osmlib.c/h */  
  setup(roads, nodes, argb[1]);

  /* TODO: Run algoritms */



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
