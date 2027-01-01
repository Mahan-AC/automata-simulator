#ifndef MACHINE_HPP
#define MACHINE_HPP

#include <iostream>
#include <vector>
#include <string>
#include <set>
#include "Structs.hpp"

class Machine{
    protected:
        int num_of_states;
        int num_of_alphabet;
        int num_of_final_states;
        int num_of_transitions;
        int num_of_stack_alphabet;
        std::string Acceptance_mode;
        std::string start_state;
        std::string Initial_stack_symbol;
        std::vector<std::string> states;
        std::vector<char> stack;
        std::vector<std::string> alphabet;
        std::vector<std::string> stack_alphabet;
        std::vector<std::string> final_states;
        bool Is_Final(const std::string& name);
        int state_index(const std::string& name);
        int alphabet_index(const std::string& symbol);
        bool state_validation(const std::string& name); 
        bool alphabet_validation(const std::string& name);
        bool stack_validation(const std::string& name);
        
        virtual void Reset();
        void Report_Language_Empty(bool check);
    
    public:
        Machine();
        virtual ~Machine() = default; 
        friend struct DPDATransition;
        friend struct showOptions;   
        bool Show_Input(showOptions opt);
        virtual void Input(std::string machine);
};


#endif