/* initializers of bit-fields: unions, unnamed bit-fields */
#include <stdio.h>

union u { int b:3; unsigned w; };
union v { unsigned :4; unsigned a:5; int b:9; };
struct s { unsigned a:4; unsigned :7; int b:4; int :0; unsigned c:6; int d; };
struct t { int :3; unsigned x:6; union u n; struct s m; unsigned :2; char z; };

union u u1 = { 1 }, u2 = { -2 }, u3 = { .w = 0x1234 };
union v v1 = { 21 }, v2 = { .b = -100 };
struct s s1 = { 12, -3, 33, 4711 }, s2 = { .b = 5, 6, 7 }, s3 = { 15 };
struct t t1 = { 60, { 2 }, { 1, 2, 3, 4 }, 'z' };
struct t t2 = { 61, 3, 5, 6, 7, 8, 'y' };              /* without inner braces */
struct s as[] = { 1, 2, 3, 4, 5, 6, 7, 8, { 9 } };
union u au[2] = { 3, { -4 } };

void su(union u *p) { printf("%d %x\n", p->b, p->w); }
void sv(union v *p) { printf("%u %d\n", p->a, p->b); }
void ss(struct s *p) { printf("%u %d %u %d\n", p->a, p->b, p->c, p->d); }
void st(struct t *p) { printf("%u %d %c ", p->x, p->n.b, p->z); ss(&p->m); }

int main(void)
{
   int i = 3;
   union u lu = { 1 }, lw = { .w = 0x4321 };
   union v lv = { 21 };
   struct s l1 = { 12, -i, 33, 4711 }, l2 = { .b = 5, 6, 7 };
   struct t l3 = { 60, { 2 }, { 1, 2, i, 4 }, 'z' }, l4 = { 61, i, 5, 6, 7, 8, 'y' };
   static struct s l5 = { 7, -8, 9, 10 };
   su(&u1); su(&u2); su(&u3); sv(&v1); sv(&v2);
   ss(&s1); ss(&s2); ss(&s3); st(&t1); st(&t2);
   printf("%d\n", (int)(sizeof as / sizeof as[0]));
   ss(as); ss(as + 1); ss(as + 2); su(au); su(au + 1);
   su(&lu); su(&lw); sv(&lv); ss(&l1); ss(&l2); st(&l3); st(&l4); ss(&l5);
   return 0;
}
