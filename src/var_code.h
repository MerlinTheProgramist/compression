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
  
  static const size_t UNIT_BITS = sizeof(D)*8;

public:
  /// ------------
  /// CONSTRUCTORS
  VarCode();
  VarCode(std::initializer_list<bool> vals);
  /// 
  const std::vector<D>& get_underlying_data() const;
  bool is_empty() const;
  size_t bit_size() const;
  void extend_by(const VarCode& other);
  void push(bool bit);
  void pop_bit();

  bool operator==(const VarCode& other) const;

  friend std::ostream& operator<<(std::ostream& os, const VarCode& code){
    for(size_t i=0; i<code.data.size()-1;++i)
      os << std::bitset<sizeof(D)*8>(code.data[i]);

    D mask{D(1)<<(sizeof(D)*8-1)};
    for(size_t i=0; i<code.last_real_bits;++i){
      os << (((code.data.back()&mask)>0)?"1":"0");
      mask >>=1;
    }
    return os;
  }

  VarCode operator+(const VarCode& other)const{
    VarCode code{*this};
    code.extend_by(other);
    return code;
  }

  VarCode& operator+=(const VarCode& other){
    extend_by(other);
    return *this;
  }
  
  template<typename T>
  VarCode(T data)
  :data({static_cast<D>(data)<<(UNIT_BITS-sizeof(T)*8)})
  ,last_real_bits{sizeof(T)*8}{
    static_assert(sizeof(T)<=sizeof(D));
    static_assert(std::is_integral_v<T>);
  }
};

VarCode operator ""_vlc(const char* str, size_t len);

