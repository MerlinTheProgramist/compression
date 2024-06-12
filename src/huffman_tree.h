#pragma once
#include "vlc_generator.h"
#include <map>
#include <memory>
#include <unordered_map>
#include <algorithm>

template<typename S=char, typename P=double>
class HuffmanTree: public VLCGenerator<S,P>{
  enum class Special{
    Literal,
    Reset,
    None,
  };
  
  struct Symbol{
    S s;
    Special special{Special::None};
    Symbol(S s, Special special=Special::None):s{s},special{special}{}
    operator S(){
      return s;
    }
    bool operator==(const Symbol& other)const{
      return other.s==this->s || (this->special!=Special::None && other.special==this->special);
    }
    // special is after everything 
    /// this operator is used for hashmap only
    bool operator<(const Symbol& other) const{
      return this->s<other.s;
    }
  };

  struct Node{
    /// if one symbol then its a leaf
    Symbol symbol;
    bool is_right{true};
    std::unique_ptr<Node> left{nullptr};
    std::unique_ptr<Node> right{nullptr};
    size_t probability{0};

    Node(Symbol symbol, size_t probability)
    :symbol{symbol}
    ,probability(probability)
    {}
    Node(std::unique_ptr<Node> _left, std::unique_ptr<Node> _right)
    :symbol{0}
    ,left{std::move(_left)}
    ,right{std::move(_right)}
    ,probability(left->probability+right->probability){
      left->is_right=false;
      right->is_right=true;
       // symbols = left->symbols;
       // symbols.reserve(left->symbols.size()+right->symbols.size());
       // symbols.insert(symbols.end(), right->symbols.begin(), right->symbols.end());
    }

    VarCode find(const Symbol& key) const{
      if(is_leaf())
        return (this->symbol==key)?VarCode{this->is_right}:VarCode{};
      else{
        VarCode code{this->right->find(key)};
        if(code.is_empty())
          code = this->left->find(key);
        if(!code.is_empty())
          code.push(this->is_right);
        return code;
      }
    }

    size_t sum_vlc_lenghts() const{
    }
        
    bool is_leaf() const{
      return !this->left;
      // return symbols.size()==1;
    }   
    // with unique_ptr there is no need for a destructor   
    // ~Node(){
    //   if(!is_leaf())
    //     delete left, delete right;
    // }
  };

  
  std::map<Symbol, size_t> symbol_table;
  const Symbol literal_symbol{0,Special::Literal};
  size_t literal_count{1};
  std::unique_ptr<Node> root {nullptr};

  // entropy calculations
  size_t total_entropy_symbols{0};
  size_t total_entropy_size{0};
  
  public:
    HuffmanTree(){
      reset();
    }

    void reset() override{
      symbol_table.clear();
      literal_count = 1;
      total_entropy_symbols = 0;
      total_entropy_size = 0;
      regenerate();
    }

    // returns standard varcode or a prefixed literal
    VarCode next(S symbol) override{
      total_entropy_symbols+=1;

      VarCode code;
      if(this->symbol_table.find(Symbol{symbol})!=this->symbol_table.end()){
        code = root->find(Symbol{symbol});

        // remove last bit (its the root), but only when its not the only one (not the root itself)
        if(code.bit_size()>1)
          code.pop_bit();

        total_entropy_size+=code.bit_size();
      }else{ // output literal symbol with the symbol itself
        code = root->find(literal_symbol);
        total_entropy_size+=code.bit_size();
        code += VarCode(symbol);
      }
    
      this->symbol_table[symbol]+=1;
      regenerate();    
      return code;
    }

    P get_average_output_entropy(){
      return static_cast<double>(total_entropy_size)/total_entropy_symbols;
    }
  private:
    void regenerate(){
      root.reset();

      static const auto compare = [](const std::unique_ptr<Node>& a, const std::unique_ptr<Node>& b){
          return a->probability > b->probability;
      };

      // sort all current symbols based on thier probability
      std::vector<std::unique_ptr<Node>> sorted{};
      sorted.push_back(std::make_unique<Node>(literal_symbol, 0));
      
      for (auto itr = symbol_table.begin(); itr != symbol_table.end(); ++itr)
        sorted.push_back(std::make_unique<Node>(itr->first, itr->second));
      sort(sorted.begin(), sorted.end(), compare);

      // std::cout << "sorted:\n";
      // for(const auto& node : sorted)
      //   std::cout << node->probability << ',';
      // std::cout << std::endl;

      
      // create Huffman tree
      while(sorted.size()>1){
        std::unique_ptr<Node> right{ std::move(sorted.back())}; 
        sorted.pop_back();

        std::unique_ptr<Node> new_node{ std::make_unique<Node>(std::move(right), std::move(sorted.back()))}; 
        sorted.pop_back();

        sorted.insert(
          std::upper_bound(sorted.begin(), sorted.end(), new_node, compare),
          std::move(new_node)
        );
      }
      // set root
      root = std::move(sorted.front());
    }
};

