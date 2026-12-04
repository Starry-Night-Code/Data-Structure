// 插入：上滤的代码实现
template <typename ElemType>
void MyHeap<ElemType>::insert(ElemType elem)
{
    heapDataVec.push_back(elem);
    ++numCounts;
    percolateUp(numCounts-1, heapDataVec[numCounts-1]);
}

template <typename ElemType>
void MyHeap<ElemType>::percolateUp(int index, ElemType value)
{
    int parentIndex = (index - 1) / 2;
    while (index > 0 && (heapDataVec[parentIndex] < value))
    {
        heapDataVec[index] = heapDataVec[parentIndex];
        index = parentIndex;
        parentIndex = (parentIndex -1) / 2;
    }
    heapDataVec[index] = value;
}

// 删除最大元素：置换+下滤
template <typename ElemType>
void MyHeap<ElemType>::delMax()
{
    ElemType value = heapDataVec[numCounts-1]; // 置
    heapDataVec[numCounts-1] = heapDataVec[0]; // 换
    //堆中元素数目减一
    --numCounts;
    percolateDown (0, value); // 下滤
}

template <typename ElemType>
void MyHeap<ElemType>:: percolateDown(int childTree, ElemType value)
{
    int index = childTree; // 目标节点索引
    int maxChid = 2*(index + 1) ; // 目标节点右子节点
    bool godown = true; // 循环下滤退出标志
    while (godown && maxChid < numCounts)
    {
        godown = false;
        if (heapDataVec[maxChid] < heapDataVec[maxChid - 1])
        --maxChid; //若左孩子大，则更新为左孩子
        if (value < heapDataVec[maxChid]) // 若父节点小于孩子，则下滤
        {
            godown = true;
            heapDataVec[index] = heapDataVec[maxChid]; //令较大值为交换值
            index = maxChid; //该交换节点索引下移
            maxChid = 2 * (maxChid + 1); //重新计算交换节点右子节点
        }
    }
    if (maxChid == numCounts)
    {
        if(value < heapDataVec[maxChid - 1]) // 令左子节点值为交换值
        {
            heapDataVec[index] = heapDataVec[maxChid - 1];
            index = maxChid - 1;
        }
    }
    heapDataVec[index] = value; //将调整值赋予交换节点
}

// 堆构建的代码实现
template <typename ElemType>
void MyHeap<ElemType>::makeHeap()
{
    //建堆的过程就是一个不断调整堆的过程，循环调用函数percolateDown调整子树
    if (numCounts < 2) return;
    //第一个需要调整的子树的根节点地址
    int parent = (numCounts) / 2 -1;
    while (1)
    {
        percolateDown(parent, heapDataVec[parent]);
        if (0 == parent) return; // 到达根节点，返回
        --parent;
    }
}

// 堆排序实现
template <typename ElemType>
void MyHeap<ElemType>::sortHeap()
{
    makeHeap();
    while (numCounts > 0)
    delMax(); // 即为每次循环的置换、下滤过程
}
// 建堆后，不停地删除堆顶，即可实现从大到小排列