#include<iostream>

#include "tokenizer.h"

int main() {
    std::string input = "if(a==1_0000_0_000u32){return 0;}";
    Tokenizer t(input);
    t.ShowOutput(t.tokenize());
    return 0;
}
