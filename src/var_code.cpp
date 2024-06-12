#include "var_code.h"

VarCode::VarCode()
  :data{0}
  ,last_real_bits(0)
  { 
  }
VarCode::VarCode(std::initializer_list<bool> vals) : 
  VarCode() { 
    for(bool val : vals)
      push(val); 
  }

  const std::vector<D>& VarCode::get_underlying_data() const{
    return this->data;
  }
  

  bool VarCode::is_empty() const{
    return bit_size()==0;
  }
  size_t VarCode::bit_size() const{

    return (data.size()-1)*UNIT_BITS+last_real_bits;
  }

void VarCode::extend_by(const VarCode& other){
  const size_t data_size_before = data.size();
  // data.reserve((bit_size()+other.bit_size()+8*sizeof(D)-1)/(8*sizeof(D)));
  if(this->last_real_bits==0){
    // there is no need to shift anything
    data.pop_back();
    data.reserve(this->data.size()+other.data.size());
    data.insert(this->data.end(), other.data.begin(), other.data.end());
  }else{
    // there is need to shift the added varcode
    data.reserve(this->data.size()+other.data.size());
    data.insert(data.end(), other.data.begin(), other.data.end());
    const size_t shift = last_real_bits;

    // mask with ones to the left
    D mask = ~((D(1)<<shift)-1);
    for(size_t i=data_size_before; i<data.size();++i){
      D moved = data[i]&mask;
      data[i-1] |= moved>>shift;
      data[i]<<=shift;
    }
    // if there is one unrelevant word, then pop it
    if(last_real_bits+other.bit_size() < UNIT_BITS)
      data.pop_back();
  }

  this->last_real_bits=(this->last_real_bits+other.last_real_bits)%(UNIT_BITS);
}
void VarCode::push(bool bit){
  data.back() |= D(bit)<<(UNIT_BITS-last_real_bits-1);
  if(++last_real_bits==UNIT_BITS){
    last_real_bits=0;
    data.push_back(0);
  }
}

void VarCode::pop_bit(){
  if(last_real_bits==0){
    last_real_bits=UNIT_BITS-1;
    data.pop_back();
  }else{
    last_real_bits-=1;
    data.back() &= ~((D(1)<<(UNIT_BITS-last_real_bits-1+1))-1);
  }
}


bool VarCode::operator==(const VarCode& other) const{
  return this->data==other.data && this->last_real_bits==other.last_real_bits;
}
  

VarCode operator ""_vlc(const char* str, size_t len){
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
  
