#include "types.h"
#include "config.h"

#include "map.h"
#include "model.h"
#include "render.h"

#include "chain.h"
#include "util.h"

#include "camera.h"
#include <windows.h>
#include <conio.h>
#include <stdio.h>
#include <string.h>

static void gotoxy(int x, int y) 
{
    COORD c = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

static void clearLine(int y) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;
    GetConsoleScreenBufferInfo(h, &info);

    COORD start = { 0, (SHORT)y };
    DWORD written;
    FillConsoleOutputCharacterA(h, ' ', info.dwSize.X, start, &written);
    FillConsoleOutputAttribute(h, info.wAttributes, info.dwSize.X, start, &written);
}

void printFileLines(const char *filename, int x, int y) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        perror(filename);
        return;
    }

    char line[1024];
    int count = y;
    while (fgets(line, sizeof line, f)) {
    	gotoxy(x,count);
    	printf("%s\n", line);
        count++;
    }
    

    if (ferror(f)) {
        perror("Error reading file");
    }

    fclose(f);
}

Camera* cam;
static void simulate_alt_enter() {
    keybd_event(VK_MENU,   0x38, 0, 0);
    keybd_event(VK_RETURN, 0x1C, 0, 0);
    keybd_event(VK_RETURN, 0x1C, 2, 0);
    keybd_event(VK_MENU,   0x38, 2, 0);
}

static void fullscreen_console() {
    HWND h = GetConsoleWindow();
    ShowWindow(h, SW_MAXIMIZE);

    CONSOLE_FONT_INFOEX cfi = { sizeof cfi };
    cfi.dwFontSize.X = 4;
    cfi.dwFontSize.Y = 6;
    wcscpy(cfi.FaceName, L"Consolas");
    SetCurrentConsoleFontEx(GetStdHandle(STD_OUTPUT_HANDLE), FALSE, &cfi);

    Sleep(100);

    CONSOLE_SCREEN_BUFFER_INFO info;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
    COORD size = {
        (SHORT)(info.srWindow.Right  - info.srWindow.Left + 1),
        (SHORT)(info.srWindow.Bottom - info.srWindow.Top  + 1)
    };
    SetConsoleScreenBufferSize(GetStdHandle(STD_OUTPUT_HANDLE), size);
}
void relative_guide()
{
	printFileLines("ascii.txt", 80, 2);
	gotoxy(85,15);
	printf("-- Control --\n");
	gotoxy(85,16);
	printf("W A S D : Move Camera\n");
	gotoxy(85,17);
	printf("I J K L : Add New Carbon\n");
	gotoxy(85,18);
	printf("Q       : Save Carbon Structure To File\n");
	gotoxy(85,19);
	printf("E       : Annotate Model\n");
	gotoxy(85,20);
	printf("O       : Remove Model Annotation\n");
	gotoxy(85,21);
	printf("P       : Quit Workspace\n");
	gotoxy(85,22);
	printf("R       : Remove Carbon\n");
	gotoxy(85,23);
	printf("SPACE   : Focus Camera to Cursor\n");
	
	gotoxy(85,25);
	printf("-- Color Guide --");
	gotoxy(85,26);
	printf("Red    : Cursor");
	gotoxy(85,27);
	printf("Brown  : Root");
	gotoxy(85,28);
	printf("White  : Unannotated Carbon");
	gotoxy(85,29);
	printf("Yellow : Degree 1 Carbon");
	gotoxy(85,30);
	printf("Blue   : Degree 2 Carbon");
	gotoxy(85,31);
	printf("Green  : Degree 3 Carbon");
	gotoxy(85,32);
	printf("Magenta: Degree 4 Carbon");
	gotoxy(85,33);
	printf("Orange : Degree 5 Carbon");
}
void main_layout()
{
	
	relative_guide();
	initMap();
	initCoordinateTable();
    root = createNewNode(4);
    cursor = root;
    
    computeBoundaries();
    loadModel();
	prepareLoadedModel(root);
    focusCamera(cam);
    cam->cameraX-=2;
	cam->cameraY-=2;
    moveCamera(cam);
}
void existing_layout(int id)
{
	system("cls");
	relative_guide();
	root = searchModel(id)->rootNode;
	dfs_reset_degree(root,NULL);
	cursor = root;
	prepareLoadedModel(root);
	focusCamera(cam);
	moveCamera(cam);
}
void choose_save_file_menu()
{
	int modelCount = countModelsInFile();
	if(modelCount == 0)
	{
		system("cls");
		printf("No Save File Detected...\n");
		getchar();
		return;
	}
	int userChoice = 0;
	while(true)
	{
		printf("Choose Model From 1-%d: ", modelCount);
		char choose[1001];
		scanf("%[^\n]", choose);
		getchar();
		sscanf(choose, "%d", &userChoice);
		if(userChoice >= 1 && userChoice<=modelCount)
		{
			existing_layout(userChoice);
			break;
		}
		printf("Index Need to Be Between 1-%d\n", modelCount);
	}
}
#define RESET "\x1b[0m"
#define BRIGHT_WHITE "\x1b[97m"
#define BLUE "\x1b[34m"
#define CYAN "\x1b[36m"
#define WHITE "\x1b[37m"

void clr() {
  CONSOLE_CURSOR_INFO info;
  info.dwSize = 100;
  info.bVisible = FALSE;
  COORD cursorPosition;
  cursorPosition.X = 0;
  cursorPosition.Y = 0;
  SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cursorPosition);
  HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
  SetConsoleCursorInfo(consoleHandle, &info);
}

void animateAscii() {
  const char *asciiArt[] = {
      "                                     *****#                             "
      "       ",
      "                           ****                  ,****                  "
      "        ",
      "                      **%   //*(((#####%%(####((((//    **(             "
      "        ",
      "                  **/  //((#%%&%&&&&&&%&&&&&&#&&&&&%(#(//   **          "
      "        ",
      "               %*   /(#(%&&&&&&&&&&&&&,,...&&&&&&&&&&&#&(#///  **       "
      "        ",
      "             **  /(#%&&&&&&&&&&&&&&,,,,,,,,...&&&&&#&&&&&&&%((/  **     "
      "        ",
      "           **  /(#&&&&&&&&&&&&&&&,,,,,,,,,,,,,..&&&&#&&&&&&&&&#(// **   "
      "        ",
      "          *  /(#&&&%#&&&&&&&&&,,,,,,,,,,,,,,,(((&&&&&&&&&&%%#&&&#(/  ** "
      "        ",
      "        ** *(#%%&&&&&&&&&&#&,,,,,,,#,,,,,,(((&&&&&&&&&&&&&&&&&&&&%#(/ "
      "%*        ",
      "       ** /(#&&&&&&&&&&&&,,,,,,,,,,,,,,,(((&&&&&&&&&&&&&&&&&&&&&&&&#(/  "
      "*       ",
      "      (* /(#&%#&&&&&&&&,,,,,,,,,,,,,,%((&&&&&,,,...&&&&&&&&&%&&&&##&#(/ "
      "%*      ",
      "      *  "
      "(#&&%&&&&&&,,,,,,,,%,,,,,,(((&&&&&,,,,,,,(..%&&&&&&&&&&&&&&&#(/ *#     ",
      "     ** "
      "/(%&&&&&&&,,,,,,,,,,,,,,%((&&&&&,,,,,,,,,,,,,...&&&&&&&&&&&&&%(/  *    "
      " ",
      "     ** "
      "/#%&&&&&&&&,,,,,,,,,,,,,,,(((&&&&,,,,,,,,,,,%,,(..%&&#&&&&&%&&#(  *    "
      " ",
      "     *  "
      "(#&&&&&&&&&&&%,,,,,(,,,,,,,,(((&&&&,,,,,,,,,,,,,,,...#&&&&&&&&#(/ *    "
      " ",
      "     ** "
      "/#%&&&&&&&&&&&&&%,,,,,,,,,,,,,,,,(((&&&&,%,,,,,,,,,,,,(..%&&&%&&#(  *   "
      "  ",
      "     ** "
      "/(%&&&&&&&&&&&&&&&%,,,,,,,,,,(((&&&&&,,,%,,,,,,,,,,,(((&&&&&&%(/  *    "
      " ",
      "      *  "
      "(#&&%&&&&&&&&&&&&&&&,,,,,%((%&&&&%,,,,,,,,,,,,,,(((&&&&&&&&&#(/ *      ",
      "      /* /(#&##&&&&&&&&&&&&&&&&%(((&&&&&,,,,,,,,,,,,,%,(((&&%&&&&%#&%(/ "
      "**      ",
      "       ** /(#&&&&&&&&&&&&&&&&&&&&&&&&%,,,%,,,,,,,,,,(((&&&&&&&&&&&&%(/  "
      "*       ",
      "        ** .(#&&&&&&&&&&&&#&&&&&&&&,,,,,,,,,,,,,,,(((&&&&&&&&&&&&&#(/ "
      "**        ",
      "          *  /(%&&&%#&&&&&&&&&&&%,,,,,,,,,,,,,%(((&&&&&&&&&%#&&%%(/  ** "
      "        ",
      "           **  ((%&&&&&&&&&&&&&&&&,,,,,,,,,,,(((&&&&%&&&&&&&&&%#(/ **   "
      "        ",
      "             **  /(#%&&&&&&&&&&&&&&&&,,,,,(((&&&&&&#&&&&&&&%((/  **     "
      "        ",
      "                *#/(#(&&&&&&&&&&&&&&&,(((&&&&&&&&&&&%&(#/(/  **         "
      "      ",
      "                  ***  /*(#%%&&#&&&&&&%&&&&&&%&&&&&%(#((/   **          "
      "        ",
      "                      ***   ///((###%%%%%(%%###((((/    **              "
      "        ",
      "                           ****                  %***                   "
      "       ",
      "                                     #*****                             "
      "         "};

  int numLines = sizeof(asciiArt) / sizeof(asciiArt[0]);
  int len = (int)strlen(asciiArt[0]);
  int steps = (len + 1) / 2;

  static char buffer[256];

  for (int step = 0; step <= steps; step += 2) {
    for (int i = 0; i < numLines; i++) {
      memset(buffer, ' ', len);
      buffer[len] = '\0';

      for (int j = 0; j < step && j < len; j++) {
        buffer[j] = asciiArt[i][j];
        if (buffer[j] == '*') {
          printf("%s%c", BRIGHT_WHITE, buffer[j]);
        } else if (buffer[j] == '&') {
          printf("%s%c", BLUE, buffer[j]);
        } else if (buffer[j] == ',') {
          printf("%s%c", CYAN, buffer[j]);
        } else {
          printf("%s%s%c", BRIGHT_WHITE, BRIGHT_WHITE, buffer[j]);
        }
      }
      for (int j = step; j < len - step; j++) {
        if (asciiArt[i][j] == ',') {
          printf("%s%c", CYAN, asciiArt[i][j]);
        } else {
          printf("%s%s ", BRIGHT_WHITE, BRIGHT_WHITE);
        }
      }
      for (int j = len - step; j < len; j++) {
        if (j >= 0 && j < len) {
          buffer[j] = asciiArt[i][j];
          if (buffer[j] == '*') {
            printf("%s%c", BRIGHT_WHITE, buffer[j]);
          } else if (buffer[j] == '&') {
            printf("%s%c", BLUE, buffer[j]);
          } else if (buffer[j] == ',') {
            printf("%s%c", CYAN, buffer[j]);
          } else {
            printf("%s%s%c", BRIGHT_WHITE, BRIGHT_WHITE, buffer[j]);
          }
        }
      }
      printf("%s\n", RESET);
    }
    if (step < steps) {
      HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
      CONSOLE_SCREEN_BUFFER_INFO csbi;
      GetConsoleScreenBufferInfo(hConsole, &csbi);
      COORD pos = {0, csbi.dwCursorPosition.Y - numLines};
      SetConsoleCursorPosition(hConsole, pos);
    }
    Sleep(10);
  }

  printf("\n");
  printf("%s            "
         "===========================================================\n",
         WHITE);
  printf("            |      Confront the challenges of learning and outgrow   "
         " |\n");
  printf("            |              the boundaries together ~ 24-2            "
         " |\n");
  printf("            "
         "===========================================================%s\n",
         RESET);
}

int main() {
	cam = initCamera(0,0,5,4);
	simulate_alt_enter();
    fullscreen_console();
    loadAllModel();
    char command[101];
	while(true)
	{
		printFileLines("ascii.txt",0,0);
		printf("\n\n");
		printf("1. New WorkSpace\n");
		printf("2. Load Existing WorkSpace\n");
		printf("3. Quit\n");
		printf(">> ");
		scanf("%[^\n]",  command);
		getchar();
		if(strcmp(command,"1")==0)
		{
			system("cls");
			main_layout();
		}
		else if(strcmp(command, "2")==0)
		{
			system("cls");
			choose_save_file_menu();
		}
		else if(strcmp(command,"3") == 0)
		{
			system("cls");
			char command[1001]; 
			while(true)
			{
				printf("Do You Really Want to Quit (Y/N): ");
				scanf("%[^\n]", command);
				getchar();
				if(strcasecmp(command,"Y")==0||strcasecmp(command,"N")==0)
				{
					break;
				}
			}
			if(strcasecmp(command,"Y")==0)
			{
				system("cls");
				animateAscii();
				break;
			}
		}
		else
		{
			printf("Unknown Command!...\n");
			getchar();
		}
		system("cls");
	}
    return 0;
}
