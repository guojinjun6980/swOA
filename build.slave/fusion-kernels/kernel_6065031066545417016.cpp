//Feature-sw_code:A1112A1112*A1112*A1112/
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_6065031066545417016(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_6065031066545417016(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_6065031066545417016(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
