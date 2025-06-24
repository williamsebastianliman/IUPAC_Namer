#ifndef CONFIG_H
#define CONFIG_H

#define UP    0
#define DOWN  1
#define LEFT  2
#define RIGHT 3
#define NONE  -1

#define MAP_ROW 50
#define MAP_COL 50

#define COORDINATE_TABLE_SIZE 30
#define CHAIN_TABLE_SIZE      30

#define CELL_WIDTH    7
#define CELL_HEIGHT   5
#define HORIZONTAL_GAP 6
#define VERTICAL_GAP   3

#define DEBUG_MODE 1
#define RED   "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE  "\033[34m"
#define RESET "\033[0m"
#define PURPLE  "\033[35m"
#define ORANGE  "\033[38;5;208m"
#define BROWN "\033[38;5;94m"

#endif
