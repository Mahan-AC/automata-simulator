#include "Machine.hpp"

Machine::Machine() : num_of_states(0), num_of_alphabet(0), num_of_final_states(0), num_of_transitions(0), num_of_stack_alphabet(0), Acceptance_mode(""), start_state(""), Initial_stack_symbol("") {}

void Machine::Reset(){
    num_of_states = 0;
    num_of_alphabet = 0;
    num_of_stack_alphabet = 0;
    num_of_final_states = 0;
    num_of_transitions = 0;
    start_state = "";
    Initial_stack_symbol = "";
    Acceptance_mode = "";
    states.clear();
    alphabet.clear();
    stack_alphabet.clear();
    final_states.clear();
}

bool Machine::Is_Final(const std::string& name){
    for(const auto& x : final_states){
        if(x == name) return true;
    }
    return false;
}

int Machine::state_index(const std::string& name){
    for(int i=0; i<num_of_states; i++){
        if(states[i] == name) return i;
    }
    return -1;
}

int Machine::alphabet_index(const std::string& symbol){
    for(int i=0; i<num_of_alphabet; i++) {
        if(alphabet[i] == symbol) return i;
    }
    return -1;
}

bool Machine::state_validation(const std::string& name){
    if(state_index(name) != -1) return true;
    return false;
}

bool Machine::alphabet_validation(const std::string& name){
    if(name == "eps") return true;
    if(alphabet_index(name) != -1) return true;
    return false;
}

bool Machine::stack_validation(const std::string& name){
    if(name == "eps") return true;
    for(char c : name){
        bool found = false;
        for(const auto& x : stack_alphabet){
            if(x.size() == 1 && x[0] == c){
                found = true;
                break;
            }
        }
        if(!found) return false;
    }
    return true;
}

bool Machine::Show_Input(showOptions opt){
    std::cout << "==============================================================" << std::endl;
    std::cout << "Your Inputs:" << std::endl << std::endl;
    std::cout << "States: ";
    for(int i = 0; i < num_of_states; i++) std::cout << states[i] << "  ";
    std::cout << std::endl;
    std::cout << "Input Alphabets: ";
    int print_alphabet_count = (opt.machine == "dpda") ? num_of_alphabet - 1 : num_of_alphabet;
    for(int i = 0; i < print_alphabet_count; i++) std::cout << alphabet[i] << "  ";
    std::cout << std::endl;

    if(opt.machine == "dpda"){
        std::cout << "Stack Alphabets: ";
        int print_stack_count = num_of_stack_alphabet - 1;
        for(int i=0; i<print_stack_count; i++) std::cout << stack_alphabet[i] << "  ";
        std::cout << std::endl;
        std::cout << "Initial stack symbol: " << Initial_stack_symbol << std::endl; 
    }

    std::cout << "Start state: " << start_state << std::endl;
    std::cout << "Final state(s): ";
    for(int i = 0; i < num_of_final_states; i++) std::cout << final_states[i] << "  ";
    std::cout << std::endl << std::endl;
    std::cout << "transitions:"<< std::endl;

    if(opt.machine == "dfa"){
        for(int q=0; q<num_of_states; q++){
            for(int a=0; a<num_of_alphabet; a++){
                if(opt.transitions[q][a] != "" && opt.transitions[q][a] != "DEAD"){
                    std::cout << states[q] << " " << alphabet[a] << " " << opt.transitions[q][a] << std::endl;
                }
            }
        }
        std::cout << "Unreachable states: ";
        for(const auto& s : opt.unreachable_states) std::cout << s << "  ";
        std::cout << std::endl;
        std::cout << "Dead states: ";
        for(const auto& s : opt.dead_states) std::cout << s << "  ";
        std::cout << std::endl;
    }else{
        for(int q=0; q<num_of_states; q++){
            for(int a=0; a<=num_of_alphabet; a++){
                for(int k=0; k<num_of_stack_alphabet; k++){
                    if(opt.dpda_transitions[q][a][k].next_state != ""){
                        std::string symbol;
                        if(a == num_of_alphabet)
                            symbol = "eps";
                        else{
                            symbol = alphabet[a];
                        }
                        std::cout << states[q] << " " << symbol << " " << opt.dpda_transitions[q][a][k].next_state << std::endl;
                        std::cout << "Current stack top: " << stack_alphabet[k] << std::endl;
                        std::cout<< "New stack top: " << opt.dpda_transitions[q][a][k].stack_top << std::endl;
                    }
                }
            }
        }
        std::cout << std::endl;
        std::cout << "Acceptance mode: " << Acceptance_mode << std::endl;
    }

    int choice;
    std::cout << "============================================================" << std::endl;
    std::cout << "Do you wish to [1]continue or [2]start again?" << std::endl;
    std::cin >> choice;
    while(std::cin.fail() || (choice != 1 && choice != 2)){
        std::cin.clear(); 
        std::cin.ignore(1000, '\n');
        std::cout << "==============================================================" << std::endl;
        std::cout << "Invalid input.\nPlease try again:" << std::endl;
        std::cout << "==============================================================" << std::endl;
        std::cin >> choice;
    }
    return choice == 1;
}

void Machine::Input(std::string machine){
    std::cout << "==============================================================" << std::endl;
    std::cout << "Enter the number of states:" << std::endl;
    std::cin >> num_of_states;
    while(std::cin.fail() || num_of_states <= 0){
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "==============================================================" << std::endl;
        std::cout << "Invalid input.\nPlease try again:" << std::endl;
        std::cin >> num_of_states;
        std::cout << "==============================================================" << std::endl;
    }
    std::cout << "==============================================================" << std::endl;
    std::cout << "Enter their names:" << std::endl;
    for(int i=0; i<num_of_states; i++){
        std::string name;
        std::cin >> name;
        while(name == "DEAD"){
            std::cout << "'DEAD' is a reserved name.\nPlease try again:" << std::endl;
            std::cin >> name;
        }   
        states.push_back(name);
    }
    std::cout << "==============================================================" << std::endl;
    std::cout << "Enter the number of input alphabet:" << std::endl;
    std::cin >> num_of_alphabet;
    while(std::cin.fail() || num_of_alphabet <= 0){
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Invalid input.\nPlease try again:" << std::endl;
        std::cin >> num_of_alphabet;
    }
    std::cout << "==============================================================" << std::endl;
    std::cout << "Enter their name(s) (Single Characters Only):" << std::endl;
    
    for(int i=0; i<num_of_alphabet; i++){
        std::string name;
        std::cin >> name;
        while(name.size() != 1 || name == "eps"){
            std::cout << "Invalid symbol. Must be a single character and not 'eps'. Try again:" << std::endl;
            std::cin >> name;
        }
        alphabet.push_back(name);
    }    
    if(machine == "dpda"){
        alphabet.push_back("eps");
        num_of_alphabet++;
    }

    if(machine == "dpda"){
        std::cout << "==============================================================" << std::endl;
        std::cout << "Enter the number of stack alphabet:" << std::endl;
        std::cin >> num_of_stack_alphabet;
        while(std::cin.fail() || num_of_stack_alphabet <= 0){
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Invalid input.\nPlease try again:" << std::endl;
            std::cin >> num_of_stack_alphabet;
        }
        std::cout << "==============================================================" << std::endl;
        
        std::cout << "Enter their name(s) (Single Characters Only):" << std::endl;
        for(int i=0; i<num_of_stack_alphabet; i++){
            std::string name;
            std::cin >> name;
            while(name.size() != 1 || name == "eps"){
                std::cout << "Invalid stack symbol. Must be a single character and not 'eps'. Try again:" << std::endl;
                std::cin >> name;
            }
            stack_alphabet.push_back(name);
        }

        stack_alphabet.push_back("eps");
        num_of_stack_alphabet++;

        std::cout << "==============================================================" << std::endl;
        std::cout << "Enter the Initial stack symbol: " << std::endl;
        std::cin >> Initial_stack_symbol;
        while(!stack_validation(Initial_stack_symbol) || Initial_stack_symbol == "eps"){
            std::cout << "Invalid state.\nInitial stack symbol should be part of our already declared stack alphabet.\nPlease try again:" << std::endl;
            std::cin >> Initial_stack_symbol;
        }
    }

    std::cout << "==============================================================" << std::endl;
    std::cout << "Enter the start state:" << std::endl;
    std::cin >> start_state;
    while(!state_validation(start_state)){
        std::cout << "Invalid state.\nstarting state should be part of our already declared states.\nPlease try again:" << std::endl;
        std::cin >> start_state; 
    }
    std::cout << "==============================================================" << std::endl;
    std::cout << "Enter the number of final states:" << std::endl;
    std::cin >> num_of_final_states;
    while(std::cin.fail() || num_of_final_states <= 0 || num_of_final_states > num_of_states){
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Invalid input.\nPlease try again:" << std::endl;
        std::cin >> num_of_final_states;
    }
    std::cout << "==============================================================" << std::endl;
    std::cout << "Enter their name(s):" << std::endl;
    for(int i=0; i<num_of_final_states; i++){
        std::string name;
        std::cin >> name;
        while(!state_validation(name)){
            std::cout << "Invalid state.\nfinal states should be part of our already declared states.\nPlease try again:" << std::endl;
            std::cin >> name;   
        }            
        final_states.push_back(name);
    }
    if(machine == "dpda"){
        std::cout << "==============================================================" << std::endl;
        std::cout << "Enter Acceptance mode:\n[1]Final State\n[2]Empty Stack " << std::endl;
        int choice;
        std::cin >> choice;
        while(std::cin.fail() || (choice != 1 && choice != 2)){
            std::cin.clear(); 
            std::cin.ignore(1000, '\n');
            std::cout << "==============================================================" << std::endl;
            std::cout << "Invalid input.\nPlease try again:" << std::endl;
            std::cin >> choice;
            std::cout << "==============================================================" << std::endl;
        }
        if(choice == 1) Acceptance_mode = "Final State";
        else if(choice == 2) Acceptance_mode = "Empty Stack";
    }
    std::cout << "==============================================================" << std::endl;
    std::cout << "Enter the number of transitions:" << std::endl;
    std::cin >> num_of_transitions;
    int x;
    if(machine == "dfa") x = num_of_alphabet*num_of_states;
    else { x = (num_of_alphabet + 1) * num_of_states * num_of_stack_alphabet; }

    while(std::cin.fail() || num_of_transitions <= 0 || num_of_transitions > (x)){
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Invalid input.\nPlease try again:" << std::endl;
        std::cin >> num_of_transitions;
    }
}

void Machine::Report_Language_Empty(bool check){
    if(check){
        std::cout << "==============================================================" << std::endl;
        std::cout << "Language check: The accepted language is EMPTY." << std::endl;
        std::cout << "No string (including the empty string) can be accepted by this FSM." << std::endl;
    }else{
        std::cout << "Language check: The accepted language is NOT empty." << std::endl;
        std::cout << "At least one string can be accepted by this FSM." << std::endl;
    }
}