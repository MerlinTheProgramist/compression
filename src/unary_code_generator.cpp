#include "vlc_generator.h"

template<typename S=char>
class UnaryCode_Generator:VLCGenerator<S>{
  size_t n{};
  public:
  UnaryCode_Generator()
  :n{0}
  {}
  void reset(){
    this->n = 0;
  }
  VarCode next(S){
    VarCode code(this->n++, true);
    code.push(0);
    return code;
  
  }
};
