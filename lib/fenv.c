/* <fenv.h>: software flags only, rounding mode is always to nearest */
#include <fenv.h>

static unsigned int fe_flags;
const fenv_t __fe_dfl_env = 0;

int feclearexcept(int e) { fe_flags &= ~(unsigned)(e & FE_ALL_EXCEPT); return 0; }
int fegetexceptflag(fexcept_t *f, int e) { *f = fe_flags & (unsigned)(e & FE_ALL_EXCEPT); return 0; }
int feraiseexcept(int e) { fe_flags |= (unsigned)(e & FE_ALL_EXCEPT); return 0; }
int fesetexceptflag(const fexcept_t *f, int e)
{
   e &= FE_ALL_EXCEPT;
   fe_flags = (fe_flags & ~(unsigned)e) | (*f & (unsigned)e);
   return 0;
}
int fetestexcept(int e) { return (int)(fe_flags & (unsigned)(e & FE_ALL_EXCEPT)); }
int fegetround(void) { return FE_TONEAREST; }
int fesetround(int r) { return r == FE_TONEAREST ? 0 : -1; }
int fegetenv(fenv_t *env) { *env = fe_flags; return 0; }
int feholdexcept(fenv_t *env) { *env = fe_flags; fe_flags = 0; return 0; }
int fesetenv(const fenv_t *env) { fe_flags = *env; return 0; }
int feupdateenv(const fenv_t *env)
{
   unsigned int f = fe_flags;
   fe_flags = *env;
   fe_flags |= f;
   return 0;
}
