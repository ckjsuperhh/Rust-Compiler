#include<iostream>

#include "tokenizer.h"

int main() {
    std::string input = "if(a==1_0000_0_000u32){return 0;}";
    Tokenizer::ShowOutput(Tokenizer::tokenize(input));
    return 0;
}
