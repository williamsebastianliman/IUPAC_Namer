#include "util.h"
#include "map.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MAX_CARBONS 10001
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

void saveModel(Node *root) {
    int maxModel = 0, m;
    FILE *in = fopen("model.txt", "r");
    if (in) {
        while (fscanf(in, "#Model%d", &m) == 1) {
            if (m > maxModel) maxModel = m;
            int c;
            while ((c = fgetc(in)) != '\n' && c != EOF) { }
        }
        fclose(in);
    }

    int thisModel = maxModel + 1;
    FILE *out = fopen("model.txt", "a");
    if (!out) {
        perror("model.txt");
        return;
    }

    fprintf(out, "\n#Model%d\n", thisModel);

    Node *queue[MAX_CARBONS];
    int head = 0, tail = 0;
    if (root) queue[tail++] = root;
    while (head < tail) {
        Node *cur = queue[head++];
        Node *nbrs[4] = { cur->up, cur->down, cur->left, cur->right };
        for (int k = 0; k < 4; k++) {
            Node *nb = nbrs[k];
            if (!nb) continue;
            int seen = 0;
            for (int i = 0; i < tail; i++) {
                if (queue[i] == nb) { seen = 1; break; }
            }
            if (!seen && tail < MAX_CARBONS) {
                queue[tail++] = nb;
            }
        }
    }

    // carbon count
    fprintf(out, "%d\n", tail);

    // each node spec: H#up#down#left#right
    for (int i = 0; i < tail; i++) {
        Node *n = queue[i];
        fprintf(out, "%d#", n->hydrogenCount);
        Node *dirs[4] = { n->up, n->down, n->left, n->right };
        for (int d = 0; d < 4; d++) {
            if (!dirs[d]) {
                fprintf(out, "N");
            } else {
                int idx = -1;
                for (int j = 0; j < tail; j++) {
                    if (queue[j] == dirs[d]) { idx = j + 1; break; }
                }
                if (idx > 0) fprintf(out, "%d", idx);
                else         fprintf(out, "N");
            }
            if (d < 3) fputc('#', out);
        }
        fputc('\n', out);
    }

    fclose(out);
}

char* getAlkaneName(int carbonCount) 
{
    return readName("alkane.txt", carbonCount);
}

char* getAlkylName(int carbonCount) 
{
    return readName("alkil.txt", carbonCount);
}

