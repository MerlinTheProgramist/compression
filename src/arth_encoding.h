#pragma once
#include <initializer_list>
#include <vector>
#include "vlc_generator.h"


template<typename S=char, typename P=double>
class ArthmeticCompressor{
  struct Pair{
    S symbol;
    P probability;
    size_t count;
    VarCode code;
  };
  std::vector<Pair> symbol_table{};
  VLCGenerator<S>& vlc_generator{};

public:
  // ArthmeticEncoder(std::initializer_list<T> alphabet);
  ArthmeticCompressor(VLCGenerator<S>& gen)
  :vlc_generator{gen}{
    
  }
  std::vector<S>                  decode(std::vector<bool> data, P value);
  std::pair<std::vector<bool>, P> encode(std::vector<S> data);  
  private:
  VarCode* try_get_code(S symbol);
  void add_symbol();
};

template<typename S, typename P>
std::pair<std::vector<bool>, P> ArthmeticCompressor<S,P>::encode(std::vector<S> data){
  vlc_generator.reset();

  VarCode code;
  for(S symbol : data){
    code += vlc_generator.next(symbol);
  }
}

template<typename S, typename P>
std::vector<S> ArthmeticCompressor<S,P>::decode(std::vector<bool> data, P value){
  vlc_generator.reset();

  VarCode code;
  for(S symbol : data){
    code += vlc_generator.next(symbol);
  }
}

