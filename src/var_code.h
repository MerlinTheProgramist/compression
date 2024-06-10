#pragma once
#include <bitset>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>

using D = uint64_t;
using sD = std::make_signed<D>::type;
class VarCode{
private:
  std::vector<D> data{};
  size_t last_real_bits{};
public:
  /// ------------
  /// CONSTRUCTORS
  VarCode()
  :last_real_bits(0){
    data.resize(1);
  }

  VarCode(bool val)
  :VarCode(){
    push(val);
  }
  VarCode(std::initializer_list<bool> vals)
  :VarCode(){
    push(vals);
  }

  /// 
  bool is_empty() const{
    return bit_size()==0;
  }
  size_t bit_size() const{
    return (data.empty())
            ?0
            :((data.size()-1)*sizeof(D)+last_real_bits);
  }
  void push(const VarCode& other){
    size_t size_before = data.size();
    data.reserve((bit_size()+other.bit_size()+8-1)/8);
    data.insert(data.end(), other.data.begin(), other.data.end());

    size_t shift = sizeof(D)*8-last_real_bits;
    sD mask = (sD(1)<<(shift+1))-1;
    for(size_t i=size_before; i<data.size();++i){
      if(i>0)
        data[i-1] |= data[i]&mask;
      data[i]<<=shift;
    }
  }
  
  void push(bool bit){
    if(++last_real_bits==sizeof(D)*8){
      last_real_bits=0;
      data.push_back(0);
    }
    data.back() = D(bit)<<(sizeof(D)*8-last_real_bits-1);
  }

  bool operator==(const VarCode& other) const{
    return this->data==other.data && this->last_real_bits==other.last_real_bits;
  }

  friend std::ostream& operator<<(std::ostream& os, const VarCode& code){
    for(size_t i=0; i<code.data.size()-1;++i)
      os << std::bitset<sizeof(D)*8>(code.data[i]);

    D mask{D(1)<<(sizeof(D)*8-1)};
    for(size_t i=0; i<code.last_real_bits;++i){
      // os << (((code.data.back()&mask)>0)?"1":"0");
      mask >>=1;
    }
    return os;
  }

};

VarCode inline operator ""_vc(const char* str, size_t len){
  VarCode code{};
  for(size_t i=0;i<len;++i)
    switch(str[i]){
      case '0':
        code.push(false);
        break;
      case '1':
        code.push(true);
        break;
      default:
        throw std::invalid_argument("varcode literal expected binary string of '1' and '0'");
    }
  return code;
}

inline void test(){
  {
    VarCode code{};
    code.push("0011101"_vc);
    code.push(false);
    std::cout <<code << std::endl;
    assert(code == "00111010"_vc);
  }
  VarCode code{};
  code.push(1);
  code.push(0);
  code.push(1);
  assert(code=="101"_vc);
  code.push("0001110"_vc);
  assert(code=="1010001110"_vc);
}
