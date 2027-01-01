#ifndef STRUCTURES_HPP
#define STRUCTURES_HPP

#include <iostream>
#include <vector>
#include <string>

struct DPDATransition{
    std::string next_state = "";
    std::string stack_top = "";
};

struct showOptions{
    std::string machine="";
    std::vector<std::vector<std::string>> transitions={};
    std::vector<std::string> unreachable_states={};
    std::vector<std::string> dead_states={};
    std::vector<std::vector<std::vector<DPDATransition>>> dpda_transitions={};
};

#endif