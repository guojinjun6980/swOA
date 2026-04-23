//Feature-sw_code:A1112expcossin
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_4743308024924413732(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_4743308024924413732(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_4743308024924413732(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
