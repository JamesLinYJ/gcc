/* { dg-do run } */
/* { dg-options "-O2 -mfdpic -fPIE" } */

extern int puts (const char *);
extern int printf (const char *, ...);

/* Read the incoming GOT without dereferencing it, so an incorrect GOT can
   be reported safely.  Linking against a shared libc exercises a change
   of GOT in puts; a static libc also has to preserve the local-call ABI.  */
static unsigned long __attribute__ ((noipa))
local_got (void)
{
  unsigned long got;

  __asm__ volatile ("mov %0, a11" : "=a" (got));
  return got;
}

int
main (void)
{
  unsigned long before = local_got ();
  unsigned long after;

  puts ("FDPIC local-call GOT check");
  after = local_got ();
  printf ("GOT before=%08lx after=%08lx match=%d\n",
          before, after, before == after);
  return before != after;
}
