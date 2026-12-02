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

#include "algorithms.h"

int is_subset_roads(road_t *subset_roads[], u64 subset_size, road_t *roads[], u64 size) {
  int i,j;
  // iterate through each road in subset_roads
  for (i = 0; i < subset_size; i++) {
    // iterate through each road in roads
    for (j = 0; j < size; j++) {
      // break early if subset_road is found in roads,
      // so the next subset_road is checked
      if (subset_roads[i] == roads[j])
        break;
    }
    // if road from subset_roads is not found, it is not a subset
    if (j == size)
      return 0;
  }
  return 1;
}

