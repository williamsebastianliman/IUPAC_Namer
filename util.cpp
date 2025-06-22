#include "util.h"
#include "map.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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

void merge2D(SmallestNodePack *arr[], int left, int mid, int right, int column)
{
	int n1 = mid-left+1;
	int n2 = right-mid;
	int* L[n1];
	int* R[n2];
	for(int i=0;i<n1;i++)
	{
		L[i] = arr[left+i]->arr;
	}
	for(int i=0;i<n2;i++)
	{
		R[i] = arr[mid+1+i]->arr;
	}
	int i = 0;
	int j = 0;
	int k = left;
	while(i<n1&&j<n2)
	{
		int currentColumn = 0;
		while(currentColumn < column)
		{
			if(L[i][currentColumn] < R[j][currentColumn])
			{
				arr[k]->arr = L[i];
				k++;
				i++;
				break;
			}
			else if(R[j][currentColumn] < L[i][currentColumn])
			{
				arr[k]->arr = R[j];
				k++;
				j++;
				break;
			}
			currentColumn++;
		}
		if(currentColumn == column)
		{
			arr[k]->arr = L[i];
			k++;
			i++;
		}
	}	
	while(i<n1)
	{
		arr[k]->arr = L[i];
		i++;
		k++;
	}
	while(j<n2)
	{
		arr[k]->arr = R[j];
		j++;
		k++;
	}
}
void mergeSort2D(SmallestNodePack *arr[], int left, int right, int column)
{
	int mid = left + (right-left)/2;
	if(left < right)
	{
		mergeSort2D(arr,left,mid, column);
		mergeSort2D(arr,mid+1,right, column);
		merge2D(arr,left,mid,right, column);
	}
}

static char *readName(const char *filename, int carbonCount) 
{
    if (carbonCount < 1) return NULL;
    FILE *f = fopen(filename, "r");
    if (!f) return NULL;

    char buf[64];
    int i;
    for (i = 1; i <= carbonCount; i++) {
        if (fscanf(f, "%63s", buf) != 1) {
            fclose(f);
            return NULL;
        }
    }
    fclose(f);

    char *out = (char *)malloc(strlen(buf) + 1);
    if (out) strcpy(out, buf);
    return out;
}

char* getAlkaneName(int carbonCount) 
{
    return readName("alkane.txt", carbonCount);
}

char* getAlkylName(int carbonCount) 
{
    return readName("alkil.txt", carbonCount);
}

