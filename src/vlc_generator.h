#pragma once
#include <vector>
#include "var_code.h"

// using VarCode = std::vector<bool>;

template<typename S=char, typename P=double>
class VLCGenerator{
  public:
  virtual void reset()=0;
  virtual VarCode next(S)=0;
  // virtual P get_average_output_entropy()=0;
};

