#include "Dfa.hpp"

DFA::DFA() : Machine() {}

void DFA::Reset(){
    Machine::Reset();  
    transitions.clear();
    unreachable_states.clear();
    dead_states.clear();
}

bool DFA::Is_Language_Empty(){
    int start = state_index(start_state);
    if(start == -1) return true;
    if(Is_Final(start_state)) return false;
    
    std::vector<bool> reachable(num_of_states, false);
    std::vector<int> storage = {start};
    reachable[start] = true;
    
    while(!storage.empty()){
        int u = storage.back();
        storage.pop_back();
        
        if(Is_Final(states[u])) return false;
        
        for(int i=0; i<num_of_alphabet; i++){
            if(transitions[u][i] == "" || transitions[u][i] == "DEAD") continue;
            
            int v = state_index(transitions[u][i]);
            if(v != -1 && !reachable[v]){
                reachable[v] = true;
                storage.push_back(v);
            }
        }
    }
    return true;
}

void DFA::Unreachable_States(){
    unreachable_states.clear();
    std::vector<bool> reachable(num_of_states, false);

    int start = state_index(start_state);
    if(start == -1) return;

    std::vector<int> storage = {start};
    reachable[start] = true;

    while(!storage.empty()){
        int u = storage.back();
        storage.pop_back();

        for(int i=0; i<num_of_alphabet; i++){
            if(transitions[u][i] == "" || transitions[u][i] == "DEAD") continue;

            int v = state_index(transitions[u][i]);
            if(v != -1 && !reachable[v]){
                reachable[v] = true;
                storage.push_back(v);
            }
        }
    }

    for(int i = 0; i < num_of_states; i++){
        if(!reachable[i] && states[i] != "DEAD") unreachable_states.push_back(states[i]);
    }
}

void DFA::Dead_States(){
    dead_states.clear();
    std::vector<bool> can_reach_final(num_of_states, false);
    std::vector<int> storage;

    for(const auto& f : final_states){
        int idx = state_index(f);
        if(idx != -1 && !can_reach_final[idx]){
            can_reach_final[idx] = true;
            storage.push_back(idx);
        }
    }

    while(!storage.empty()){
        int v = storage.back();
        storage.pop_back();

        for(int u = 0; u < num_of_states; u++){
            if(can_reach_final[u]) continue;

            for(int i=0; i<num_of_alphabet; i++){
                if(transitions[u][i] == states[v]){
                    can_reach_final[u] = true;
                    storage.push_back(u);
                    break;
                }
            }
        }
    }

    for(int i = 0; i < num_of_states; i++){
        if(!can_reach_final[i] && states[i] != "DEAD") dead_states.push_back(states[i]);
    }
}

void DFA::Making_Dead(){
    if(state_index("DEAD") == -1){
        states.push_back("DEAD");
        transitions.push_back(std::vector<std::string>(num_of_alphabet, ""));
        num_of_states++;
    }

    int dead = state_index("DEAD");

    for(int q=0; q<num_of_states; q++){
        for(int a=0; a<num_of_alphabet; a++){
            if (transitions[q][a] == "") transitions[q][a] = "DEAD";
        }
    }

    for(int a=0; a<num_of_alphabet; a++){
        transitions[dead][a] = "DEAD";
    }
}

bool DFA::Run_String(const std::string& test, int n){
    std::cout << "**************************************************************" << std::endl;
    std::cout << n << ")Input string: " << (test.empty() ? "eps" : test) << std::endl;
    std::cout << "Start at state: " << start_state << std::endl;

    std::string current = start_state;
    int cur = state_index(current);
    if(cur == -1){
        std::cout << "Halted at state: (invalid start)" << std::endl;
        std::cout << "Result: Rejected" << std::endl;
        std::cout << "**************************************************************" << std::endl;
        return false;
    }

    for(char c : test){
        std::string sym(1, c);
        int a = alphabet_index(sym);
        if(a == -1){
            std::cout << "Read '" << c << "' -> invalid symbol (not in alphabet)" << std::endl;
            std::cout << "Execution halted early." << std::endl;
            std::cout << "Result: Rejected" << std::endl;
            std::cout << "**************************************************************" << std::endl;
            return false;
        }

        const std::string& next = transitions[cur][a];
        if(next == "" || next == "DEAD"){
            std::cout << "Read '" << c << "' -> entered/no transition from " << current << " to DEAD state" << std::endl;
            std::cout << "Execution halted early." << std::endl;
            std::cout << "Result: Rejected" << std::endl;
            std::cout << "**************************************************************" << std::endl;
            return false;
        }

        std::cout << "Read '" << c << "'-> move from " << current << " to " << next << std::endl;
        current = next;
        cur = state_index(current);
        if(cur == -1){
            std::cout << "Execution halted early." << std::endl;
            std::cout << "Result: Rejected" << std::endl;
            std::cout << "**************************************************************" << std::endl;
            return false;
        }
    }

    std::cout << "Halted at state: " << current << std::endl;
    bool ans = Is_Final(current);
    std::cout << "Result: " << (ans ? "Accepted" : "Rejected") << std::endl;
    std::cout << "**************************************************************" << std::endl;
    return ans;
}

void DFA::Input(std::string machine){
    Machine::Input(machine);
    
    std::cout << "==============================================================" << std::endl;
    std::cout << "Enter transitions:" << std::endl;
    transitions.assign(num_of_states, std::vector<std::string>(num_of_alphabet, ""));
    int tmp = num_of_transitions;
    while(tmp > 0){
        std::string start, end, input;
        std::cout << "==============================================================" << std::endl;
        std::cout << "Enter the start state:" << std::endl;
        std::cin >> start;
        while(!state_validation(start)){
            std::cout << "==============================================================" << std::endl;
            std::cout << "Invalid state.\nStarting state should be part of our already declared states.\nPlease try again:" << std::endl;
            std::cin >> start;
            std::cout << "==============================================================" << std::endl;
        }
        std::cout << "Enter the end state:" << std::endl;
        std::cin >> end;
        while(!state_validation(end)){
            std::cout << "==============================================================" << std::endl;
            std::cout << "Invalid state.\nEnding state should be part of our already declared states.\nPlease try again:" << std::endl;
            std::cin >> end;
            std::cout << "==============================================================" << std::endl;
        }
        std::cout << "Enter the input symbol:" << std::endl;
        std::cin >> input;
        while(!alphabet_validation(input)){
            std::cout << "==============================================================" << std::endl;
            std::cout << "Invalid alphabet input.\nInput should be part of our alphabet.\nPlease try again:" << std::endl;
            std::cin >> input;
            std::cout << "==============================================================" << std::endl;
        }
        int from = state_index(start);
        int sym = alphabet_index(input);
        int to   = state_index(end);
        if(from == -1 || sym == -1 || to == -1){
            std::cout << "==============================================================" << std::endl;
            std::cout << "Invalid transition\nPlease try again\n";
            std::cout << "==============================================================" << std::endl;
            continue;
        }
        if(transitions[from][sym] != ""){
            std::cout << "Transition from " << start << " on " << input
                    << " already exists (" << transitions[from][sym] << ")\n Please try again:" << std::endl;
            continue;
        }
        transitions[from][sym] = end;
        tmp--;
    }

    Unreachable_States();
    Dead_States();
    Making_Dead();

    showOptions opt;
    opt.machine = "dfa";
    opt.dead_states = dead_states;
    opt.unreachable_states = unreachable_states;
    opt.transitions = transitions;

    bool check = Show_Input(opt);

    if(check){
        std::cout << "==============================================================" << std::endl;
        bool is_empty = Is_Language_Empty();
        Report_Language_Empty(is_empty);
        std::cout << "==============================================================" << std::endl;

        int num_of_tests;
        std::cout << "==============================================================" << std::endl;
        std::cout << "Enter the number of tests you want to check:" << std::endl;
        std::cin >> num_of_tests;
        while(std::cin.fail() || num_of_tests <= 0){
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Invalid input.\nPlease try again:" << std::endl;
            std::cin >> num_of_tests;
        }

        std::cin.ignore(1000, '\n');
        for(int i = 0; i < num_of_tests; i++){
            std::string test;
            std::cout << "string test (" << i + 1 << ") :" << std::endl;
            std::getline(std::cin, test);
            std::cout << std::endl;
            Run_String(test, i+1);
            std::cout << std::endl;
        }
    }else{
        Reset();
        DFA::Input(machine);
    }
}