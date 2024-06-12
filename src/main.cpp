#include "huffman_tree.h"
#include "var_code.h"
#include <cmath>
#include <fstream>

// #ifdef DEBUG
//   #define DEBUG_PRINT(x) std::cerr << x << 
// #else
//   #define DEBUG_PRINT 
// #endif

inline void vlc_test(){
  {
    VarCode code{"0011101"_vlc};
    code.push(true);
    // std::cout << code.bit_size() << std::endl;
    // std::cout << code << std::endl;
    assert(code.bit_size()==8);
    assert(code == "00111011"_vlc);
  }
  {
    VarCode code{};
    code.push(1);
    code.push(0);
    code.push(1);
    // std::cout << code << std::endl;
    assert(code=="101"_vlc);
    code.extend_by("0001110"_vlc);
    // std::cout << code << std::endl;
    assert(code=="1010001110"_vlc);
  }
  {
    VarCode code{};
    for(int i=0;i<100;++i){
      code.push(0);
      assert(code.bit_size()==i+1);
      // std::cout << code << std::endl;
    }
  }
  {
    assert("10011"_vlc.bit_size()==5);

    VarCode code{};
    code.extend_by("10011"_vlc);
    // std::cout << code << std::endl;
    assert(code.bit_size()==5);
    assert(code == "10011"_vlc);
  }
  {
    VarCode code{};
    code += "10011"_vlc + "00101"_vlc;
    // std::cout << code << std::endl;
    assert(code.bit_size()==10);
    assert(code == "1001100101"_vlc);
  }
}


const double entropy_divergence_threashhold = 1.4l;


int main(int argc, char** argv){
  vlc_test();

  if(argc<2) return 1;
  char* input_name = argv[1];
  std::string output_name{(argc==3)?argv[2]:(std::string(input_name)+".hff")};

  VarCode code{};
  {
    std::ifstream file(input_name);
    file.unsetf(std::ios_base::skipws); // don't skip whitespaces
  
    HuffmanTree hm_tree{};

    size_t symbols_total{0};
    std::unordered_map<char, size_t> symbol_counts{};

    size_t last_size = code.bit_size();    
    char c;
    while(file >> c){
      auto char_code = hm_tree.next(c);
      code += char_code;

      // std::cout << c << " : " << char_code << std::endl;
      assert(last_size<code.bit_size());
      last_size=code.bit_size();

      symbol_counts[c]+=1;
      symbols_total+=1;
      // current_entropy = static_cast<double>(last_size)/symbols_total;// hm_tree.get_average_output_entropy();
      const double current_entropy = hm_tree.get_average_output_entropy();

      double suggested_entropy = 0;
      for(const auto& [key, count] : symbol_counts){
        double probability = static_cast<double>(count)/static_cast<double>(symbols_total);
        suggested_entropy -= std::log2(probability)*probability;
      }

      if(current_entropy > suggested_entropy+entropy_divergence_threashhold){
        std::cerr<< "above suggested entropy by: " << current_entropy-suggested_entropy << std::endl;
      }
    }
  }

  std::ofstream file(output_name);
  const auto bit_size = code.bit_size();

  const auto data = code.get_underlying_data();
  file.write(reinterpret_cast<const char*>(&data[0]), data.size()*sizeof(D));
  file.close();


  
  // ArthmeticCompressor encoder{};
}
