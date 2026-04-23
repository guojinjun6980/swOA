//Feature-sw_code:A0012A1102axb*A1112A1112-dxb*-
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_17988520462433045664(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_17988520462433045664(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_17988520462433045664(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
