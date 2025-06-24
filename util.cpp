#include "util.h"
#include "map.h"
#include "config.h"
#include "model.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MAX_CARBONS 10001
#define TABLE_SIZE 100

ModelRoot* model_table_head[TABLE_SIZE];
ModelRoot* model_table_tail[TABLE_SIZE];
void setTableUp()
{
	for(int i=0;i<TABLE_SIZE;i++)
	{
		model_table_head[i] = NULL;
		model_table_tail[i] = NULL;
	}
}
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
            return "?";
        }
    }
    fclose(f);

    char *out = (char *)malloc(strlen(buf) + 1);
    if (out) strcpy(out, buf);
    return out;
}

void saveModelToFile(Node *root) {
    int maxModel = 0, m;
    char buf[256];

    FILE *in = fopen("model.txt", "r");
    if (in) {
        while (fgets(buf, sizeof buf, in))
            if (sscanf(buf, "#Model%d", &m) == 1 && m > maxModel)
                maxModel = m;
        fclose(in);
    }

    int thisModel = maxModel + 1;
    FILE *out = fopen("model.txt", "a");
    if (!out) { perror("model.txt"); return; }

    if (maxModel > 0) fputc('\n', out);
    fprintf(out, "#Model%d\n", thisModel);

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
            for (int i = 0; i < tail; i++)
                if (queue[i] == nb) { seen = 1; break; }
            if (!seen && tail < MAX_CARBONS)
                queue[tail++] = nb;
        }
    }

    fprintf(out, "%d\n", tail);

    for (int i = 0; i < tail; i++) {
        Node *n = queue[i];
        fprintf(out, "%d#%d#%d#",
                n->hydrogenCount,
                n->coordinateX,
                n->coordinateY);

        Node *dirs[4] = { n->up, n->down, n->left, n->right };
        for (int d = 0; d < 4; d++) {
            if (!dirs[d]) {
                fputc('N', out);
            } else {
                int idx = -1;
                for (int j = 0; j < tail; j++)
                    if (queue[j] == dirs[d]) { idx = j+1; break; }
                if (idx > 0) fprintf(out, "%d", idx);
                else         fputc('N', out);
            }
            if (d < 3) fputc('#', out);
        }
        fputc('\n', out);
    }

    fclose(out);
}
ModelRoot* createNewModelRoot(int identifier, Node* root)
{
	ModelRoot* newModelRoot = (ModelRoot*)malloc(sizeof(ModelRoot));
	newModelRoot->identifier = identifier;
	newModelRoot->next = NULL;
	newModelRoot->prev = NULL;
	newModelRoot->rootNode = root;
}
int hash_index(int id)
{
	return id%TABLE_SIZE;
}
void insertModelToTable(int identifier, Node* root)
{
	int idx = hash_index(identifier);
	ModelRoot* modelRoot =  createNewModelRoot(identifier, root);
	if(model_table_head[idx] == NULL)
	{
		model_table_head[idx] = model_table_tail[idx] = modelRoot;
	}
	else
	{
		model_table_tail[idx]->next = modelRoot;
		modelRoot->prev = model_table_tail[idx];
		model_table_tail[idx] = modelRoot;
	}
}
ModelRoot* searchModel(int identifier)
{
	int idx = hash_index(identifier);
	ModelRoot* temp = model_table_head[idx];
	while(temp!=NULL)
	{
		if(temp->identifier == identifier)
		{
			return temp;
		}
		temp = temp->next;
	}
	return NULL;
}
Node* loadModelFromFile(int modelToLoad) {
    FILE *f = fopen("model.txt", "r");
    if (!f) { perror("model.txt"); return NULL; }

    char buf[256];
    int modelNum, lastModel = 0;
    while (fgets(buf, sizeof buf, f))
        if (sscanf(buf, "#Model%d", &modelNum) == 1 && modelNum > lastModel)
            lastModel = modelNum;
    if (modelToLoad == 0) modelToLoad = lastModel;

    rewind(f);
    int found = 0;
    while (fgets(buf, sizeof buf, f))
        if (sscanf(buf, "#Model%d", &modelNum) == 1
         && modelNum == modelToLoad) {
            found = 1;
            break;
        }
    if (!found) { fclose(f); return NULL; }

    int N;
    if (!fgets(buf, sizeof buf, f)
     || sscanf(buf, "%d", &N) != 1
     || N < 1 || N > MAX_CARBONS) {
        fclose(f);
        return NULL;
    }

    Node *nodes[MAX_CARBONS];
    int upIdx[MAX_CARBONS],
        dnIdx[MAX_CARBONS],
        lfIdx[MAX_CARBONS],
        rtIdx[MAX_CARBONS];

    for (int i = 0; i < N; i++) {
        if (!fgets(buf, sizeof buf, f)) { N = i; break; }

        int H, x, y;
        char upb[16], dnb[16], lfb[16], rtb[16];
        if (sscanf(buf,
                   "%d#%d#%d#%15[^#]#%15[^#]#%15[^#]#%15s",
                   &H, &x, &y,
                   upb, dnb, lfb, rtb) != 7) {
            H = 0; x = y = 0;
            strcpy(upb,"N");
            strcpy(dnb,"N");
            strcpy(lfb,"N");
            strcpy(rtb,"N");
        }

        upIdx[i] = (upb[0]=='N' ? 0 : atoi(upb));
        dnIdx[i] = (dnb[0]=='N' ? 0 : atoi(dnb));
        lfIdx[i] = (lfb[0]=='N' ? 0 : atoi(lfb));
        rtIdx[i] = (rtb[0]=='N' ? 0 : atoi(rtb));

        nodes[i] = createNewNode(H);
        nodes[i]->coordinateX = x;
        nodes[i]->coordinateY = y;
    }
    fclose(f);

    for (int i = 0; i < N; i++) {
        if (upIdx[i] > 0 && upIdx[i] <= N)
            linkModel(nodes[i], nodes[upIdx[i]-1], UP);
        if (dnIdx[i] > 0 && dnIdx[i] <= N)
            linkModel(nodes[i], nodes[dnIdx[i]-1], DOWN);
        if (lfIdx[i] > 0 && lfIdx[i] <= N)
            linkModel(nodes[i], nodes[lfIdx[i]-1], LEFT);
        if (rtIdx[i] > 0 && rtIdx[i] <= N)
            linkModel(nodes[i], nodes[rtIdx[i]-1], RIGHT);
    }

    return (N>0 ? nodes[0] : NULL);
}

int countModelsInFile() {
    FILE *f = fopen("model.txt", "r");
    if (!f) {
        return 0;
    }
    int count = 0;
    char line[256];
    int modelNum;
    while (fgets(line, sizeof line, f)) {
        if (sscanf(line, "#Model%d", &modelNum) == 1) {
            count++;
        }
    }
    fclose(f);
    return count;
}

void loadAllModel()
{
	int modelCount = countModelsInFile();
	for(int i=1;i<=modelCount;i++)
	{
		insertModelToTable(i,loadModelFromFile(i));
	}
}

char* getAlkaneName(int carbonCount) 
{
	char* alkane = readName("alkane.txt", carbonCount);
	if(strcasecmp(alkane,"?")==0)
	{
		return "polyalkane";
	}
    return alkane;
}

char* getAlkylName(int carbonCount) 
{
	char* alkil = readName("alkil.txt", carbonCount);
	if(strcasecmp(alkil,"?")==0)
	{
		return "polyalkyl";
	}
    return alkil;
}
char* getPrefix(int count)
{
	char* prefix = readName("prefix.txt", count-1);
	if(strcasecmp(prefix,"?")==0)
	{
		return "poly";
	}
	return prefix;
}

int alkylNameToIndex(const char *alkylName) {
    FILE *f = fopen("alkil.txt", "r");
    if (!f) {
        perror("alkil.txt");
        return -1;
    }

    char buf[64];
    int idx = 1;
    while (fscanf(f, "%63s", buf) == 1) {
        if (strcmp(buf, alkylName) == 0) {
            fclose(f);
            return idx;
        }
        idx++;
    }

    fclose(f);
    return -1;
}

