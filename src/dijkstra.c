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

#include <math.h>
#include <stdlib.h>
#include <stdbool.h>
#include "algorithms.h"

node_t **dijkstra(node_t *nodes[], u64 nodes_size,
                  node_t *start_node, node_t *end_node, u64 *path_size) {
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