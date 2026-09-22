/* { dg-do compile } */
/* { dg-options "-O2 -mfdpic -fPIE -fdump-rtl-expand" } */

extern int external_function (int);
extern volatile int external_object;

static int __attribute__ ((noipa))
local_function (int value)
{
  return value + external_object;
}

int
call_external_then_local (int value)
{
  int result = external_function (value);

  return local_function (result);
}

/* Both calls consume A11: the external call needs its descriptor's GOT,
   and the local call needs the restored caller GOT.  Omitting the latter
   dependency lets optimization delete the restoration between the calls.  */
/* { dg-final { scan-rtl-dump-times {\(use \(reg:SI 11 a11\)\)} 2 "expand" } } */
/* { dg-final { scan-assembler "call0\\s+local_function" } } */
/* { dg-final { scan-assembler-not "local_function@GOTFUNCDESC" } } */
