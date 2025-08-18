cmake_minimum_required(VERSION 3.28)
project(Compiler_trial)

set(CMAKE_CXX_STANDARD 23)

add_executable(Compiler_trial main.cpp
        tokenizer.h
        parser.h
        AST_node.h
        semantic.h
        semantic.cpp
        AST_node.cpp
)
