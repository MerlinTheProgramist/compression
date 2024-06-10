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

  // ArthmeticEncoder(std::initializer_list<T> alphabet);
  ArthmeticCompressor(VLCGenerator<S>& gen)
  :vlc_generator{gen}{
    
  }
  std::vector<S> decode(std::vector<bool> data, P value);

  std::pair<std::vector<bool>, P> encode(std::vector<S> data){
    vlc_generator.reset();
    for(S symbol : data){
      VarCode code = vlc_generator.next(symbol);
      
    }
  }
  
  private:
  VarCode* try_get_code(S symbol);
  void add_symbol();
};
