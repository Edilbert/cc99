#ifndef _FENV_H
#define _FENV_H
/* The software floating point always rounds to nearest; exceptions are
   not detected by the arithmetic, the flags can only be set explicitly
   with feraiseexcept / fesetexceptflag. */
typedef unsigned int fenv_t;
typedef unsigned int fexcept_t;
#define FE_INVALID    1
#define FE_DIVBYZERO  4
#define FE_OVERFLOW   8
#define FE_UNDERFLOW  16
#define FE_INEXACT    32
#define FE_ALL_EXCEPT 61
#define FE_TONEAREST  0
extern const fenv_t __fe_dfl_env;
#define FE_DFL_ENV    (&__fe_dfl_env)
int feclearexcept(int excepts);
int fegetexceptflag(fexcept_t *flagp, int excepts);
int feraiseexcept(int excepts);
int fesetexceptflag(const fexcept_t *flagp, int excepts);
int fetestexcept(int excepts);
int fegetround(void);
int fesetround(int round);
int fegetenv(fenv_t *envp);
int feholdexcept(fenv_t *envp);
int fesetenv(const fenv_t *envp);
int feupdateenv(const fenv_t *envp);
#endif
