#include "contract.hpp"
#include <cassert>
int main(){using namespace contract;
 Response a{200,{{"content-type","application/json"}},{{"ok","true"},{"count","2"}}};
 Expected e{200,{{"content-type","application/json"}},{{"ok","true"}}};
 assert(compare(a,e).passed);
 e.status=201;assert(!compare(a,e).passed);
 e.status=200;e.fields.push_back({"missing","x"});auto r=compare(a,e);assert(!r.passed&&r.failures.size()==1);
 return 0;
}