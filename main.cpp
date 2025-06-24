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
	printf("P       : Quit Workspace");
	gotoxy(85,23);
	printf("-- Color Guide --");
	gotoxy(85,24);
	printf("Red    : Cursor");
	gotoxy(85,25);
	printf("Brown  : Root");
	gotoxy(85,26);
	printf("White  : Unannotated Carbon");
	gotoxy(85,27);
	printf("Yellow : Deegre 1 Carbon");
	gotoxy(85,28);
	printf("Blue   : Deegre 2 Carbon");
	gotoxy(85,29);
	printf("Green  : Deegre 3 Carbon");
	gotoxy(85,30);
	printf("Magenta: Deegre 4 Carbon");
	gotoxy(85,31);
	printf("Orange : Deegre 5 Carbon");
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
			printf("Thanks For Using The Program!...\n");
			getchar();
			break;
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
