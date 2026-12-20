#include "../examples/PhoneSetup/Retry.h"
#include <assert.h>
int main() {
  SavedNetworkRetry r;
  for (uint32_t t=0; t<180000; t+=1000) assert(!r.due(t,true,false));
  assert(r.due(180000,false,false));
  assert(!r.due(209999,false,false));
  assert(r.due(210000,false,false));
  assert(!r.due(211000,false,true));
  assert(!r.due(250000,false,true));
  assert(r.due(251000,false,false));
  assert(!r.due(252000,true,false));
  const uint32_t edge = UINT32_MAX-5000U;
  assert(r.due(edge,false,false));
  assert(!r.due(edge+29999U,false,false));
  assert(r.due(edge+30000U,false,false));
}
