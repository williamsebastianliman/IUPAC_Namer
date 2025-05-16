#include "util.h"
#include "map.h"

int normalizeX(int x) {
    return x - mapMinX;
}

int normalizeY(int y) {
    return normalizedBoundariesY - (y - mapMinY);
}

char* countToCarbon(int hydrogenCount) {
  switch (hydrogenCount) {
    case 0: return " C ";
    case 1: return "CH ";
    case 2: return "CH2";
    case 3: return "CH3";
    case 4: return "CH4";
    default: return "??";
  }
}

