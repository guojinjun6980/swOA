//Feature-sw_code:A1102A1102+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_13678541340789269977(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_13678541340789269977(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_13678541340789269977(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
