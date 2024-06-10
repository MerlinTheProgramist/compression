#pragma once
#include "vlc_generator.h"
#include <map>
#include <unordered_map>
#include <algorithm>

template<typename S=char>
class HuffmanTree:VLCGenerator<S>{
  struct Symbol{
    S s;
    bool special{false};
    Symbol(S s, bool special=false):s{s},special{special}{}
    operator S(){
      return s;
    }
    bool operator==(const Symbol& other)const{
      return other.s==this->s || (other.special && this->special);
    }
    // special is before everything 
    /// this operator is used for hashmap only
    bool operator<(const Symbol& other) const{
      return this->s<other.s || (this->special && !other.special);
    }
  };

  struct Node{
    /// if one symbol then its a leaf
    Symbol symbol;
    bool is_right;
    Node* left{nullptr};
    Node* right{nullptr};
    size_t probability{0};

    Node(Symbol symbol, size_t probability)
    :symbol{symbol}
    ,probability(probability)
    {}
    Node(Node* left, Node* right)
    :symbol{0}
    ,left{left}
    ,right{right}
    ,probability(left->probability+right->probability){
      left->is_right=false;
      right->is_right=true;
       // symbols = left->symbols;
       // symbols.reserve(left->symbols.size()+right->symbols.size());
       // symbols.insert(symbols.end(), right->symbols.begin(), right->symbols.end());
    }

    VarCode find(Symbol key){
      VarCode code;
      if(is_leaf())
        return (this->symbol==key)?VarCode{this->is_right}:VarCode{};
      else{
        code = this->right->find(key);
        if(code.is_empty())
          code = this->left->find(key);
        if(!code.is_empty())
          code.push(this->is_right);
        return code;
      }
    }
        
    bool is_leaf(){
      return this->left==nullptr;
      // return symbols.size()==1;
    }      
    ~Node(){
      if(!is_leaf())
        delete left, delete right;
    }
  };

  
  std::map<Symbol, size_t> symbol_table;
  const Symbol literal_symbol{0,true};
  size_t literal_count{1};
  Node* root {nullptr};
  
  public:
    HuffmanTree(){
      reset();
    }

    void reset() override{
      symbol_table.clear();
      literal_count = 1;
      regenerate();
    }

    /// return varcode, or empty if varcode is  
    VarCode next(S symbol) override{
      VarCode code;
      if(this->symbol_table.find(symbol)!=symbol_table.end())
        code = root->find(Symbol{symbol});
      else
        code = root->find(literal_symbol);

      this->symbol_table[symbol]+=1;
      regenerate();    
      return code;
    }

  private:
    void regenerate(){
      delete root;

      static const auto compare = [](Node* a, Node* b){
          return a->probability > b->probability;
      };

      // sort all current symbols based on thier probability
      std::vector<Node*> sorted{};
      sorted.push_back(new Node(literal_symbol, 1));
      
      for (auto itr = symbol_table.begin(); itr != symbol_table.end(); ++itr)
        sorted.push_back(new Node(itr->first, itr->second));
      sort(sorted.begin(), sorted.end(), compare);

      // create Huffman tree
      while(sorted.size()>1){
        Node* right = sorted.back(); 
        sorted.pop_back();
        Node* new_node = new Node(right, sorted.back()); 
        sorted.pop_back();

        sorted.insert(
          std::upper_bound(sorted.begin(), sorted.end(), new_node, compare),
          new_node
        );
      }
      // set root
      root = sorted.front();
    }
};

