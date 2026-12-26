void insertSort(int data[], int l, int r)
{
    int auxiliary;
    for (int i = l+1; i <= r; i++)
    {
        if (data[i] < data[i - 1])
        {
	        auxiliary = data[i];
            int j = i - 1;
            while (j >= l && data[j] > auxiliary)
            {
                data[j + 1] = data[j];
                j -= 1;
            }
            data[j + 1] = auxiliary;
        }
    }
}

void ShellSort(int data[], int count)
{
    int step;
    int auxiliary;
    for (step = count / 2; step > 0; step /= 2) // 从数组第step个元素开始
    {
        for (int i = step; i < count; i++) // 每个元素与自己组内的数据进行直接插入排序
        {
            if (data[i] < data[i - step]) // 插入排序的第一次判断
            {    
                auxiliary = data[i]; // 需要往前插入，对待插入数据进行缓存
                int j = i - step;          
                while (j >= 0 && data[j] > auxiliary) // 对同组前面数据检测，前面数据大则循环后移
                {
                    data[j + step] = data[j];
                    j -= step;
                }
                data[j + step] = auxiliary; // 插入数据
            }
         }
     }
}

static void merge(int data[], int first, int mid, int last, int sorted[])
{
    int i = first, j = mid;
    int k = 0;
    while (i < mid && j < last)
        if (data[i] <= data[j]) // 归并
            sorted[k++] = data[i++];
        else
            sorted[k++] = data[j++];
    while (i < mid) sorted[k++] = data[i++]; // 拷贝两个子序列中的剩余元素
    while (j < last) sorted[k++] = data[j++];
    for (int v = 0; v < k; v++) 
        data[first + v] = sorted[v]; // 将排序后结果覆盖原数组
}

static void mergeSort(int data[], int first, int last, int sorted[])
{
    if (first + 1 < last)
    {
        int mid = (first + last) / 2;
        mergeSort(data, first, mid, sorted);
        mergeSort(data, mid, last, sorted);
        merge(data, first, mid, last, sorted);
    }
}

void bubbleSort(int data[], int count)
{
    int temp;
    int pass = 1; bool exchange = true; // 从第一趟开始
    while (pass < count && exchange)
    {    
        exchange = false; // 某趟是否有交换的标志，初始为无交换
        for (int j = count - 1; j >= pass; j--) // 从最后元素开始到第一个未排序元素
            if (data[j - 1] > data[j]) // 若需要交换则置换元素
            {  
                temp = data[j - 1];
                data[j - 1] = data[j];
                data[j] = temp;
                exchange = true;
            }
        pass++;
    }
}

void quickSort(int data[], int l, int r)
{
    if(l < r)
    {
        int pivotL = l, pivotR = r, x = data[l];
        while(pivotL < pivotR)
        {
            while(pivotL < pivotR && data[pivotR] > x)
                pivotR--;
            if(pivotL < pivotR)
                data[pivotL++] = data[pivotR];
            while(pivotL < pivotR && data[pivotL] <= x)
                pivotL++;
            if(pivotL < pivotR)
                data[pivotR--] = data[pivotL];
        }
        data[pivotL] = x;
        quickSort(data, l, pivotL-1);
        quickSort(data, pivotL+1, r);
    }
}

int partition(int data[], int l, int r)
{
    int pivotL = l, pivotR = r, x = data[l];
    while(pivotL < pivotR)
    {
        while(pivotL < pivotR && data[pivotR] > x)
            pivotR--;
        if(pivotL < pivotR)
            data[pivotL++] = data[pivotR];
        while(pivotL < pivotR && data[pivotL] <= x)
            pivotL++;
        if(pivotL < pivotR)
            data[pivotR--] = data[pivotL];
    }
    data[pivotL] = x;
    return pivotL;
}

int M;

void quickSort_a(int data[], int l, int r)
{
    if (r - l <= M) // 当序列长度小于M时进行插入排序
        insertSort(data, l, r);
    else
    {   
        int pivot = partition(data, l, r);
        quickSort_a(data, l, pivot - 1);   // 递归调用处理左子序列 
        quickSort_a(data, pivot + 1, r);   // 递归调用处理右子序列
    }
}

const int S = 10;

void quickSort_b_aux(int data[], int l, int r)
{
    if (r - l + 1 <= S)
        return;

    int pivot = partition(data, l, r);
    quickSort_b_aux(data, l, pivot - 1);
    quickSort_b_aux(data, pivot + 1, r);
}

void quickSort_b(int data[], int l, int r)
{
    quickSort_b_aux(data, l, r);
    insertSort(data, l, r);
}

void Swap(int &a, int &b)
{
    int temp;
    temp = a;
    a = b;
    b = temp;
}

void quickSort_c_aux(int data[], int l, int r)
{
    if (r - l + 1 <= S)
        return;

    // 三数取中
    int mid = (l + r) / 2;
    int min = l;

    if (data[mid] < data[min]) min = mid;
    if (data[r] < data[min]) min = r;

    if (min != r)
        Swap(data[min], data[r]);

    if (mid != l && data[mid] < data[l])
        Swap(data[mid], data[l]);

    int pivot = partition(data, l, r);
    quickSort_c_aux(data, l, pivot - 1);
    quickSort_c_aux(data, pivot + 1, r);
}

void quickSort_c(int data[], int l, int r)
{
    quickSort_c_aux(data, l, r);
    insertSort(data, l, r);
}

void selectSort(int Data[], int count)
{
    int i, j, index, temp;
    for (i = count - 1; i > 0; i--) // 从后往前
    {
        index = i;
        for (j = 0; j < i; j++) // 遍历前面未排序，选择最大元素
        {
            if (Data[j] > Data[index]) index = j;
        }
        if (index != i) // 交换
        {
            temp = Data[i];
	        Data[i] = Data[index];
            Data[index] = temp;
        }
    }
}

int quickSelect (int data[], int k, int l, int r)
{
    int pivot = partition(data, l, r);
    if(k==pivot) return data[pivot];
    else if(k<pivot) return quickSelect(data, k, l, pivot - 1);   
    else return quickSelect(data, k-pivot-1, pivot+1, r);
}
