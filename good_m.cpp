#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <algorithm>
using namespace std;
int main()
{
  srand(time(NULL));
  int T=2;
  int n = 100000;
  printf("%d\n", T);
  while (T--)
  {
    int k = rand() % 100 +2;
    for (int i = 1; i <= n; i++)
    {
      printf("%d", rand() % 9 + 1);
    }
    printf(" %d\n", k);
  }
  return 0;
}
