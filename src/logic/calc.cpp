/*
 * Copyright (C) 2026 Omega493

 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.

 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.

 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

#include <iostream>

#include "calc.h"

static double add(const double x, const double y) { return x + y; }
static double subtract(const double x, const double y) { return x - y; }
static double multiply(const double x, const double y) { return x * y; }
static double divide(const double x, const double y) { return x / y; }

CALC_API double choose_func(const double a, const double b, const char op) {
  switch (op) {
    case '+': return add(a, b);
    case '-': return subtract(a, b);
    case '*': return multiply(a, b);
    /*
    case '/': {
      if (!b) {
        std::cout << "Ah yes" << std::endl;
        return -1;
      }
      return divide(a, b);
    }*/
    default: {
      std::cout << "Unknown operator, default rc: ";
      return 0;
    }
  }
}
