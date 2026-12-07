#pragma once
#include <string>
#include <utility>
#include <vector>
namespace contract {
struct Response { int status; std::vector<std::pair<std::string,std::string>> headers; std::vector<std::pair<std::string,std::string>> fields; };
struct Expected { int status; std::vector<std::pair<std::string,std::string>> headers; std::vector<std::pair<std::string,std::string>> fields; };
struct Result { bool passed; std::vector<std::string> failures; };
inline Result compare(const Response& a,const Expected& e) {
 Result r{true,{}};
 if(a.status!=e.status) r.failures.push_back("status");
 for(const auto& x:e.headers){bool found=false;for(const auto& y:a.headers)if(y.first==x.first&&y.second==x.second){found=true;break;}if(!found)r.failures.push_back("header:"+x.first);}
 for(const auto& x:e.fields){bool found=false;for(const auto& y:a.fields)if(y.first==x.first&&y.second==x.second){found=true;break;}if(!found)r.failures.push_back("field:"+x.first);}
 r.passed=r.failures.empty();return r;
}
}