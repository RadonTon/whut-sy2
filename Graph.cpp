
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

#include "Graph.h"

//变量共享
extern Graph m_Graph;

void Init(void){
	for (int i = 0; i < 20; i++){
		for (int j = 0; j < 20; j++){
			m_Graph.m_aAdjMatrix[i][j] = 0; // 权值信息初始化为0
		}
		m_Graph.m_nVexNum = 0; // 景点数目初始化为0
	}
}


bool InsertVex(Vex sVex){
	if (m_Graph.m_nVexNum == 20){
		// 顶点已满
		return false;
	}
	m_Graph.m_aVexs[m_Graph.m_nVexNum++] = sVex; // 插入顶点信息
	return true;
}


bool InsertEdge(Edge sEdge){
	if (sEdge.vex1 < 0 || sEdge.vex1 >= m_Graph.m_nVexNum || sEdge.vex2 < 0 || sEdge.vex2 >= m_Graph.m_nVexNum){
		// 下标越界
		return false;
	}
	// 插入边的信息
	m_Graph.m_aAdjMatrix[sEdge.vex1][sEdge.vex2] = sEdge.weight;
	m_Graph.m_aAdjMatrix[sEdge.vex2][sEdge.vex1] = sEdge.weight;
	return true;
}

Vex GetVex(int v){
	return m_Graph.m_aVexs[v];
}

int FindEdge(int nVex, Edge aEdge[]){
	int k = 0;

	// 遍历整个图的邻接矩阵
	for (int i = 0; i < 20; i++){
		if (m_Graph.m_aAdjMatrix[nVex][i] != 0 && nVex != i){
			// 得到边的信息
			aEdge[k].vex1 = nVex;
			aEdge[k].vex2 = i;
			aEdge[k].weight = m_Graph.m_aAdjMatrix[nVex][i];
			k++;
		}
	}
	return k;
}

void DFS(int nVex, bool isVisited[], int &nIndex, PathList &pList){
	isVisited[nVex] = true;		  
	pList->vexs[nIndex++] = nVex; // 顶点++

	int num = 0; // 计算有多少节点被访问
	for (int i = 0; i < m_Graph.m_nVexNum; i++){
		if (isVisited[i]){ 
			num++;
		}
	}

	if (num == m_Graph.m_nVexNum){ // 如果所有节点都被访问过,保存复制


		pList->next = new Path;
		for (int i = 0; i < m_Graph.m_nVexNum; i++){
			pList->next->vexs[i] = pList->vexs[i];
		}
		pList = pList->next;
		pList->next = NULL;
	}
	else{
		for (int w = 0; w < m_Graph.m_nVexNum; w++){ 
			if (m_Graph.m_aAdjMatrix[nVex][w] > 0 && !isVisited[w]){									  
				DFS(w, isVisited, nIndex, pList); 
				isVisited[w] = false;			  
				nIndex--;						
			}
		}
	}
}

void DFSTraverse(int nVex, PathList &pList){
//
	int nIndex = 0;
	bool bVisited[20] = {0};
	DFS(nVex, bVisited, nIndex, pList);
}


//操作4 最短路
int FindShortPath(int nVexStart, int nVexEnd, Edge aPath[]){

    const int INF = 1e9;
    int nVexNum = m_Graph.m_nVexNum;

    // 记录从起点到各点的最短距离
    std::vector<int> dist(nVexNum, INF);
    // 记录前驱
    std::vector<int> pre(nVexNum, -1);

    std::vector<bool> visited(nVexNum, false);

    //小根堆
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq;

    dist[nVexStart] = 0;
    pq.push({0, nVexStart});

    while (!pq.empty()){
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (visited[u]) continue; 
        visited[u] = true;

        if (u == nVexEnd) break; //已找到终点

        for (int v = 0; v < nVexNum; v++){
            int weight = m_Graph.m_aAdjMatrix[u][v];

            if (weight > 0 && dist[u] + weight < dist[v]){
                dist[v] = dist[u] + weight;
                pre[v] = u; //路径记录
                pq.push({dist[v], v});
            }
        }
    }

    //终点不可达
    if (dist[nVexEnd] == INF) return 0;

    std::vector<int> tempPath;
    for (int cur=nVexEnd; cur!=-1;cur=pre[cur]){
        tempPath.push_back(cur);
    }
    std::reverse(tempPath.begin(), tempPath.end()); 


    int nIndex = 0;
    for (int i = 0; i  < tempPath.size()-1; i++){
        aPath[nIndex].vex1 = tempPath[i];
        aPath[nIndex].vex2 = tempPath[i+1];
        aPath[nIndex].weight = m_Graph.m_aAdjMatrix[tempPath[i]][tempPath[i+1]];
        nIndex++;
    }

    return nIndex; // 返回路径中的边数
}


//并查集
int FindRoot(int parent[], int v) {
    if (parent[v] == -1) return v;
    return parent[v] = FindRoot(parent, parent[v]); 
}
void Union(int parent[], int x, int y) {
    int rootX = FindRoot(parent, x);
    int rootY = FindRoot(parent, y);
    if (rootX != rootY) parent[rootX] = rootY;
}
//比较函数
bool CompareEdges(const Edge& a, const Edge& b) {
    return a.weight < b.weight;
}

//操作5
void FindMinTree(Edge aPath[]) {
    // 1. 收集所有有效的边
    std::vector<Edge>allEdges;
    for (int i = 0; i < m_Graph.m_nVexNum; i++) {
        for (int j = i + 1; j < m_Graph.m_nVexNum; j++) {
            // 排除无边情况（0或无穷大）
            if (m_Graph.m_aAdjMatrix[i][j] != 0 && m_Graph.m_aAdjMatrix[i][j] < 1e9) {
                allEdges.push_back({i, j, m_Graph.m_aAdjMatrix[i][j]});
            }
        }
    }


    std::sort(allEdges.begin(), allEdges.end(), CompareEdges);

    //初始化
    int parent[100]; 
    for(int i =0;i<100;i++)parent[i]=-1;

    //选边
    int edgeCount = 0;
    for (size_t i = 0; i < allEdges.size(); i++) {
        if (edgeCount >= m_Graph.m_nVexNum - 1) break;

        int u = allEdges[i].vex1;
        int v = allEdges[i].vex2;

        if (FindRoot(parent, u) != FindRoot(parent, v)) {
            aPath[edgeCount++] = allEdges[i];
            Union(parent, u, v);
        }
    }
}