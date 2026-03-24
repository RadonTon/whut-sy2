#pragma once

// 图的顶点信息
struct Vex{
	int num;		 // 景点编号
	char name[20];	 // 景点名字
	char desc[1024]; // 景点介绍
};

// 存储边的信息；
struct Edge{
	int vex1;	//边的第一个顶点
	int vex2;	//边的第二个顶点
	int weight; //权值
};

//邻接矩阵存图
struct Graph{
	int m_aAdjMatrix[20][20]; // 邻接矩阵
	Vex m_aVexs[20];		  // 顶点信息数组
	int m_nVexNum;			  //顶点个数
};


// 定义链表 PathList 来保存所有路径
typedef struct Path{
	int vexs[20]; // 保存一条路径
	Path *next;	  // 下一条路径
} *PathList;


void Init(void);

bool InsertVex(Vex sVex);
bool InsertEdge(Edge sEdge);
Vex GetVex(int v);
int FindEdge(int nVex, Edge aEdge[]);
void DFSTraverse(int nVex, PathList &pList);
int FindShortPath(int nVexStart, int nVexEnd, Edge aPath[]);
int FindRoot(int parent[], int v);
void Union(int parent[], int x, int y);
bool CompareEdges(const Edge& a, const Edge& b);
void FindMinTree(Edge aPath[]);