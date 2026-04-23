//Feature-sw_code:S2A1102*S2A1102*/A1102-A1102S2-/
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_6151473719594853315(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_6151473719594853315(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_6151473719594853315(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
