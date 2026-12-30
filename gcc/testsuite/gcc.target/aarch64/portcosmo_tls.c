/* { dg-do compile } */
/* { dg-options "-O2 -fportcosmo -ffixed-x18 -ffixed-x28 -mtp=tpidr_el0" } */

#define __COSMOPOLITAN__ 1

__thread int tls_variable __attribute__((tls_model("local-exec")));

int
read_tls (void)
{
  return tls_variable;
}

void
write_tls (int value)
{
  tls_variable = value;
}

/* { dg-final { scan-assembler-times {bl\t__get_tls_x[0-9]+} 2 } } */
/* { dg-final { scan-assembler-not {mrs\tx[0-9]+, tpidr_el0} } } */
/* { dg-final { scan-assembler-not {x28} } } */
