#include <stdio.h>
#define DBG(fmt, ...) printf("[%s] " fmt "\n", __func__, __VA_ARGS__)
#define STR(x) #x
_Pragma("once")
struct P { int x, y; char name[8]; };
struct F { int n; int d[]; };
union U { int i; char c[2]; };
int arr[10] = { [2] = 5, [7] = 9, 10, [0] = 1 };
struct P gp = { .y = 3, .name = "abc", .x = -1 };
struct P pa[3] = { [1].x = 11, [2] = { .name = "z" }, [0].name[1] = 'q' };
union U gu = { .c = { 1, 2 } };
static inline int sq(int x) { return x * x; }
_Static_assert(sizeof(int) == 2, "int is 16 bit");
int sumv(int n, const int *restrict p) { int s = 0; for (int i = 0; i < n; i++) s += p[i]; return s; }
int g(int a[static 3]) { return a[0] + a[2]; }
double hx = 0x1.8p3;
int main(void)
{
   int i;
   for (int i = 0; i < 10; i++) printf("%d ", arr[i]);
   printf("\n%d %d %s\n", gp.x, gp.y, gp.name);
   printf("%d %d %s %d %c\n", pa[1].x, pa[0].x, pa[2].name, pa[0].name[0], pa[0].name[1]);
   struct P *p = &(struct P){ .x = 4, .y = 5 };
   printf("%d %d\n", p->x, p->y);
   printf("%d\n", sumv(4, (int[]){ 1, 2, 3, 4 }));
   printf("%d %d\n", g((int[3]){ 7, 8, 9 }), sq(12));
   DBG("x=%d y=%d", 1, 2);
   printf("%s %g\n", STR(a + b), hx);
   int loc[5] = { [4] = 4, [1] = 1 };
   for (i = 0; i < 5; i++) printf("%d", loc[i]);
   struct P lp = { .name = { [2] = 'k' }, .y = 9 };
   printf(" %d %d %d\n", lp.y, lp.x, lp.name[2]);
   // comment
   printf("%d %d\n", gu.c[0], gu.c[1]);
   const char *fn = __func__; printf("%s\n", fn);
   static struct F *fp; (void)fp;
   printf("%u\n", (unsigned)sizeof(struct F));
   int x = (int){ 42 }; printf("%d\n", x);
   return 0;
}
