#include "rex.h"

void rem_stat::set_stat(int flag)
  {
    if(flag < 256) bitSet(intern_status,flag);
  }

  bool rem_stat::get_stat(int flag)
  {
    return bitRead(intern_status,flag);
  }
