//Feature-sw_code:A1102dyf
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_13165228146000490350(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_13165228146000490350(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_13165228146000490350(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
