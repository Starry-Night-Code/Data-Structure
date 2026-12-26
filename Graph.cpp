template <typename Tv> // 顶点对象
class Vertex
{
    Tv data; // 数据
    int inDegree, outDegree; // 出入度数
    VStatus status; // 顶点遍历的状态,包括UNDISCOVERED, DISCOVERED, VISITED
    int dTime, fTime; // 时间标签，用于遍历
    int parent; int priority; // 在遍历树中的父节点、优先级数
    Vertex ( Tv const& d = ( Tv )0 ) : // 构造新顶点
    data(d), inDegree(0), outDegree(0), dTime(-1), fTime(-1),
    status(UNDISCOVERED), parent(-1), priority(INT_MAX) {}
};

template <typename Te>
class Edge // 边对象
{
    Te data; // 数据
    int weight; // 权重
    EType type; // 边遍历类型, UNDETERMINED, TREE, CROSS, FORWARD, BACKWARD
    Edge (Te const& d, int w) : data(d), weight(w), type(UNDETERMINED) {} // 构造
};

template <typename Tv, typename Te> // 顶点类型、边类型
class GraphMatrix : public Graph<Tv, Te> // 基于向量，以邻接矩阵形式实现的图
{
    private:
        Vector<Vertex<Tv>> V; // 顶点集（向量）
        Vector<Vector<Edge<Te>*>> E; // 边集（邻接矩阵）
    public:
        GraphMatrix() { n = e = 0; } // 构造
        ~GraphMatrix() // 析构
        {
            for ( int j = 0; j < n; j++ ) // 所有动态创建的
                for ( int k = 0; k < n; k++ ) // 边记录
                    delete E[j][k]; // 逐条清除
        }
        virtual int insert ( Tv const& vertex ); // 顶点的动态插入
        virtual Tv remove ( int i ) ; // 顶点的动态删除
        virtual void insert ( Te const& edge, int w, int i, int j ); // 边的动态操作
        virtual Te remove ( int i, int j ); // 边的动态操作
};

template <typename Tv, typename Te>
virtual int GraphMatrix<Tv, Te>::insert ( Tv const& vertex ) // 插入顶点，返回编号
{
    for ( int j = 0; j < n; j++ )
        E[j].insert ( NULL ); // 各顶点预留一条潜在的关联边
    n++; // 顶点数目加1
    E.insert(Vector<Edge<Te>*> (n,n,(Edge<Te>*)NULL)); // 创建新顶点对应的边向量
    return V.insert (Vertex<Tv>(vertex)); // 顶点向量增加一个顶点
} // 复杂度：O(n)
/*
Vector的构造函数
Vector ( int c = DEFAULT_CAPACITY, int s = 0, T v = 0 ) // 容量为c、规模为s、所有元素初始为v
{
    _elem = new T[_capacity = c];
    for ( _size = 0; _size < s; _elem[_size++] = v );
}
*/

template <typename Tv, typename Te>
virtual Tv remove ( int i ) // 删除第i个顶点及其关联边（0 <= i < n）
{
    for ( int j = 0; j < n; j++ ) // 所有出边
        if ( exists ( i, j ) ) // 边(i, j)是否存在
        {
            delete E[i][j];
            V[j].inDegree--; // 逐条删除
        }
    E.remove ( i );
    n--; // 删除第i行
    Tv vBak = vertex ( i ); // 调用成员函数，获取第 i 个顶点的数据
    V.remove ( i ); // 删除顶点i
    for ( int j = 0; j < n; j++ ) // 所有入边
        if ( Edge<Te> * e = E[j].remove ( i ) )
        {
            delete e;
            V[j].outDegree--; // 逐条删除
        }
    return vBak; // 返回被删除顶点的信息
} // 复杂度：O(n)

template <typename Tv, typename Te>
virtual void GraphMatrix<Tv, Te>::insert ( Te const& edge, int w, int i, int j ) // 插入权重为w的边e = (i, j)
{
    if ( exists ( i, j ) ) return; // 确保该边尚不存在
    E[i][j] = new Edge<Te> ( edge, w ); // 创建新边
    e++; // 更新边计数
    V[i].outDegree++; // 更新关联顶点度数
    V[j].inDegree++; // 更新关联顶点度数
}

template <typename Tv, typename Te>
virtual Te GraphMatrix<Tv, Te>::remove ( int i, int j ) // 删除顶点i和j之间的联边
{
    Te eBak = edge ( i, j ); // edge(v,u): 边所对应的数据域，备份后删除边记录
    delete E[i][j];
    E[i][j] = NULL;
    e--; // 更新边计数
    V[i].outDegree--;
    V[j].inDegree--; // 更新关联顶点的度数
    return eBak; // 返回被删除边的信息
}
// 复杂度：O(1)，邻接矩阵，边的动态操作复杂度低
// 邻接矩阵，顶点的动态操作复杂度高，空间复杂度也较高O(n2)

// 邻接表
private:
    Vector< Vertex< Tv > > V; //顶点集（向量）
    Vector< List< Edge<Te> *> > E; //边集（邻接表）
    // 空间总量较低O(n+e)，一般e与n为同量级
    // exist(v,u)需O(n)
    // 顶点插入操作降低为O(1)
    // 顶点删除复杂度仍较高O(n+e)
    // 枚举v发出的边，仅O(1+outDegree(v))，而非O(n)

template <typename Te>
class Edge
{
    Te data; // 边的数据
    int weight; // 边的权重
    EType type; // 边的类型
    int v; // 边指向的顶点(新增)
};

void Graph<Tv, Te>::BFS ( int v, int& clock )
{
    Queue<int> Q;
    status ( v ) = DISCOVERED; // status(v): 顶点v的状态
    Q.enqueue ( v );
    dTime ( v ) = ++clock;
    while ( !Q.empty() )
    {
        int v = Q.dequeue();
        for ( int u = firstNbr ( v ); -1 < u; u = nextNbr ( v, u ) ) // firstNbr(v): 求顶点v的首邻接顶点, nextNbr(v,u): 在v的邻接顶点中u的后继
            if ( UNDISCOVERED == status ( u ) )
            {
                status ( u ) = DISCOVERED;
                Q.enqueue (u);
                dTime ( u ) = ++clock;
                type ( v, u ) = TREE; // type(v,u): 边在遍历中所属的类型
                parent ( u ) = v; // parent(v): 顶点v在图遍历中的父节点
            }
            else
            {
                type ( v, u ) = CROSS;
            }
        status ( v ) = VISITED;
    }
}

template <typename Tv, typename Te>
void Graph<Tv, Te>::bfs ( int s ) // 广度优先搜索BFS算法（全图）
{
    reset(); int clock = 0; int v = s; // 初始化
    do // 逐一检查所有顶点
        if ( UNDISCOVERED == status ( v ) ) // 一旦遇到尚未发现的顶点
            BFS ( v, clock ); // 即从该顶点出发启动一次BFS
    while ( s != ( v = ( ++v % n ) ) ); // 按序号检查，故不漏不重
}

template <typename Tv, typename Te> // 广度优先搜索BFS算法（单个连通域）
void Graph<Tv, Te>::BFS ( int v, int& clock )
{
    Queue<int> Q; status ( v ) = DISCOVERED; Q.enqueue ( v ); // 初始化起点
    while ( !Q.empty() ) // 在Q变空之前，不断取出队首顶点v
    {
        int v = Q.dequeue();
        fTime ( v ) = ++clock;
        for ( int u = firstNbr ( v ); -1 < u; u = nextNbr ( v, u ) ) // 枚举v邻居
            if ( UNDISCOVERED == status ( u ) ) // 若u尚未被发现，则
            {
                status ( u ) = DISCOVERED; Q.enqueue ( u ); // 发现该顶点
                type ( v, u ) = TREE; parent ( u ) = v; // 引入树边拓展支撑树
            }
            else // 若u已被发现，或者甚至已访问完毕，则
            {
                type ( v, u ) = CROSS; // 将(v, u)归类于跨边
            }
        status ( v ) = VISITED; // 至此，当前顶点访问完毕
    }
} // 时间复杂度O(n+e)，可应用于连通域分解、边权值相同下的最短路径

template <typename Tv, typename Te>
void Graph<Tv, Te>::DFS ( int v) // 深度优先搜索DFS算法（单个连通域）
{
    status (v) = DISCOVERED; // 设置v已被访问，此处可加代码，如打印等
    for (int u = firstNbr ( v ); -1 < u; u = nextNbr ( v, u ))
        if (UNDISCOVERED == status ( u ) )
            DFS ( u ); // 深搜v所有未访问过邻居u
    status (v) = VISITED;
}

template <typename Tv, typename Te> // 深度优先搜索DFS算法（全图）
void Graph<Tv, Te>::dfs ( int s ) // 基本版，无边状态，无时间计数
{
    reset(); int v = s; // 初始化
    do // 逐一检查所有顶点
        if ( UNDISCOVERED == status ( v ) ) // 一旦遇到尚未发现的顶点
            DFS ( v ); // 即从该顶点出发启动一次DFS
    while ( s != ( v = ( ++v % n ) ) ); // 按序号检查，故不漏不重
}

void minSpanTreePrim(MGraph g) // Prim的实现(非教材版本)
{
    int min, i, j, k;
    int pred[MAXVEX];
    int cutcost[MAXVEX];
    cutcost[0] = 0; // 0节点直接加入生成树，其割边权重为0
    pred[0] = 0; // 0节点前驱为自己
    for (i = 1; i<g.numVertexes; i++) // 将节点0加入后，更新其他每个节点的割边权重
    {
        cutcost[i] = g.arc[0][i]; // 割边权重更新(初始化)
        pred[i] = 0; // 初始化各节点的前驱为节点0
    }
    for (i = 1; i<g.numVertexes; i++) // 循环nV-1次,查找最小割边节点加入
    {
        min = INFINITY; // 设置最小
        for (j = 1; j<g.numVertexes; j++) // 循环节点1至节点nV-1，判断哪个节点加入生成树
        {
            if (cutcost[j] != 0 && cutcost[j]<min)
            {
                min = cutcost[j]; // 更新最小割边权重为j的割边权重
                k = j; // 设置j为当前生成树准备加入的节点
            }
        }
        printf("(%d,%d)", pred[k], k); // k加入生成树，并输出其前驱
        cutcost[k] = 0; // 表示该点k已经加入生成树
        for (j = 1; j<g.numVertexes; j++) // 该循环检查在k加入后，各顶点割边权重是否更新
        {
            if (cutcost[j] != 0 && g.arc[k][j]<cutcost[j])
            {
                cutcost[j] = g.arc[k][j]; // j点的割边权重更新
                pred[j] = k; // 设置j点的割边连接的点k
            }
        }
    }
} // 时间复杂度O(n2)，可通过优先级队列和邻接表降低
  // 优先级队列：优化第一个 for 循环，不再遍历全部顶点寻找最小割边。
  // 邻接表：优化第二个 for 循环，只更新相邻顶点的割边权重。

// Bellman和Ford算法实现
#define MAX 0x3f3f3f3f
#define N 1010
int nodenum, edgenum, original; // 点，边，起点  
typedef struct Edge
{
	int u, v; // u为起点，v为终点
	int cost; // 边的权重
}Edge;

Edge edge[N];
int dist[N], pred[N];

void print_path(int root) // 打印最短路的路径（反向）
{  
    while (root != pred[root]) // 前驱
    {  
        printf("%d-->", root);
        root = pred[root];
    }
    if (root == pred[root])
        printf("%d\n", root);
}

bool Bellman_Ford()
{
    for (int i = 1; i <= nodenum; ++i) // 初始化（不是第一次迭代）
        dist[i] = (i == original ? 0 : MAX);
    for (int k = 1; k <= nodenum - 1; ++k) // nodenum-1次迭代
        for (int j = 1; j <= edgenum; ++j) // 对原公式n2次松弛，简化为e次边的松弛
            if (dist[edge[j].u] != MAX && dist[edge[j].v]>dist[edge[j].u]+edge[j].cost)
            {   
                dist[edge[j].v]=dist[edge[j].u]+edge[j].cost;
                pred[edge[j].v] = edge[j].u;
            }
    bool negative = false; // 判断是否含有负权回路  
    for (int j = 1; j <= edgenum; ++j) // 再做一次迭代看是否有任意边可改进，若是则有负权和回路
        if(dist[edge[j].u] != MAX && dist[edge[j].v] > dist[edge[j].u]+edge[j].cost)
        {
            negative = true;
            break;
        }
    return negative;
}


int main()
{
    scanf("%d%d%d", &nodenum, &edgenum, &original);
    pred[original] = original;
    for (int j = 1; j <= edgenum; ++j)
    {
        scanf("%d%d%d",&edge[j].u, &edge[j].v, &edge[j].cost);
    }
    if (Bellman_Ford())
        for(int i = 1; i <= nodenum; ++i) // 每个点最短路  
        {
            printf("%d\n", dist[i]);
            printf("Path:");
            print_path(i);
        }
    else
        printf("have negative circle\n");
    return 0;
}

// Floyd 算法
void Floyd()
{
    for (k = 1; k <= n; k++)
        for (i = 1; i <= n; i++)
            for (j = 1; j <= n; j++)
                if (e[i][j]>e[i][k]+e[k][j])
                {
                    e[i][j]=e[i][k]+e[k][j];
                    p[i][j]=p[i][k];
                }
} // 时间复杂度O(n3)

// 拓扑排序算法实现
template<typename Tv, typename Te>
bool Graph<Tv, Te>::TS ()
{
    Stack<int> S; 
    for(int i=0; i<n; i++)
        if(V[i].inDegree==0)
            S.push(i);
    if(S.size()==0)
        return false;
    while ( !S.empty() )
    {
        int v = S.pop();
        status ( v ) = DISCOVERED;
        for ( int u = firstNbr ( v ); -1 < u; u = nextNbr ( v, u ) )
            if ( UNDISCOVERED == status ( u ) )
		        if((--V[u].inDegree)==0)
                    S.push(u);
	}
    for(int i=0; i<n; i++)
        if(status (i) != DISCOVERED)
            return false;
    return true;
}
