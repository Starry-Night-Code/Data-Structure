#include<cstring>

int* buildNext ( char* P ) // 构造模式串P的next表
{
   int m = strlen ( P ), j = 0; // “主”串指针
   int* N = new int[m]; // next表
   int t = N[0] = -1; // 模式串指针
   while ( j < m - 1 )
      if ( 0 > t || P[j] == P[t] ) // 匹配
      {
         j ++; t ++;
         N[j] = t; 
      } 
      else // 失配
         t = N[t];
   return N;
} // 时间复杂度为 O(m)，空间复杂度为 O(m)

int* buildNextval ( char* P ) // 构造模式串P的next表
{
   int m = strlen ( P ), j = 0; // “主”串指针
   int* N = new int[m]; // next表
   int t = N[0] = -1; // 模式串指针
   while ( j < m - 1 )
      if ( 0 > t || P[j] == P[t] ) // 匹配
      {
         j ++; t ++;
         if(P[j] == P[t])
            N[j] = N[t];
         else
            N[j] = t; 
      } 
      else // 失配
         t = N[t];
   return N;
} // 时间复杂度为 O(m)，空间复杂度为 O(m)

// 令k=2*i-j
// 由while循环的分析，每进行一次while循环，k至少+1
// k的最大值不超过2*imax-jmin=2n+1，故while循环至多执行2n+1次。为此，复杂度为O(n)
int match ( char* P, char* T ) // KMP算法
{
   int* next = buildNext ( P ); // 构造next表，复杂度O(m)
   int n = strlen ( T ), i = 0; // 文本串指针，复杂度O(n)
   int m = strlen ( P ), j = 0; // 模式串指针，复杂度O(m)
   while ( j < m  && i < n ) // 自左向右逐个比对字符
      if ( j < 0 || T[i] == P[j] ) // 若匹配，或P已移出最左侧
         { i ++;  j ++; } // 则转到下一字符，i，j每次加1，等价于k每次加1
      else 
         j = next[j]; // 模式串右移，i不变，j至少减1，故k至少加1
   delete [] next; // 释放next表，复杂度O(1)
   return i - j;
}

