//Feature-sw_code:A1102expcossin
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_7942752616442578157(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_7942752616442578157(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_7942752616442578157(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
