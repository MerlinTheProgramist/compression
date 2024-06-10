#pragma once
#include <vector>
#include "var_code.h"

// using VarCode = std::vector<bool>;

template<typename S=char>
class VLCGenerator{
  public:
  virtual void reset()=0;
  virtual VarCode next(S)=0;
};

