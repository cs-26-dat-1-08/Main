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

#pragma once
#include "osmlib.h"
#include "raylib.h"

// Window settings
#define MINWIDTH 960.0
#define MINHEIGHT 540.0
#define WINDOWTITLE_NODE "Visualising nodes"
#define WINDOWTITLE_EDGE "Visualising path"
#define TARGET_FPS 3

// Drawing settings
#define NODE_RADIUS 1
#define NODE_COLOR ORANGE

typedef struct road_set {
  road_t **roads;
  u64 roads_size;
  Color color;
} road_set_t;

/*
 * Visualises nodes in a given array using raylib.
 * Runs in a loop until disturbed by user input.
 *
 * @param[in] node_t** nodes array of pointers to nodes.
 * @param[in] u64 size size of nodes-array
 */
void visualise_nodes(node_t **nodes, u64 size);

/*
 * Visualises road sets using raylib.
 * Runs in a loop until disturbed by user input.
 * Multiple road sets can be passed, roads are drawn over according to order.
 *
 * @param[in] node_t** nodes array of pointers to nodes.
 * @param[in] u64 size size of nodes-array.
 * @param[in] int line thickness of roads.
 * @param[in] u64 amount of road_sets to draw.
 * @param[in] road_set_t road_set to draw.
 */
void visualise_roads(node_t *nodes[], u64 size, int line_thickness, u64 arg_count, ... );
