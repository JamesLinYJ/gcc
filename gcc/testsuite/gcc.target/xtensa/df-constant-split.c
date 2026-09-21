/* { dg-do compile } */
/* { dg-options "-O2 -mauto-litpools" } */

/* Both zero and nonzero integer words must remain valid after split2.
   The SFmode form used to ICE when building libgcc with auto litpools.  */
double positive_zero (void) { return 0.0; }
double negative_zero (void) { return -0.0; }
double one (void) { return 1.0; }
double fraction (void) { return 3.141592653589793; }
void store_constants (volatile double *p)
{
  p[0] = 0.0;
  p[1] = -0.0;
  p[2] = 1.0;
  p[3] = 3.141592653589793;
}
