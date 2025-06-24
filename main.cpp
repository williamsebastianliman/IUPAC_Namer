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

void main_layout()
{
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
		printf("-- IUPAC WorkSpace --\n");
		printf("1. New WorkSpace\n");
		printf("2. Load Existing WorkSpace\n");
		printf("3. Quit\n");
		printf(">> ");
		scanf("%[^\n]",  command);
		getchar();
		if(strcmp(command,"1")==0)
		{
			main_layout();
		}
		else if(strcmp(command, "2")==0)
		{
			choose_save_file_menu();
		}
		else if(strcmp(command,"3") == 0)
		{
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
