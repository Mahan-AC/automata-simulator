#include "Dpda.hpp"

DPDA::DPDA() : Machine() {}

void DPDA::print_stack(){
    for(char x : stack){
        std::cout << x << " ";
    }
    std::cout << std::endl;
}

void DPDA::Reset(){
    Machine::Reset();
    dpda_transitions.clear(); 
}

int DPDA::stack_index(const std::string& name){
    for(int i=0; i<num_of_stack_alphabet; i++){
        if(stack_alphabet[i] == name) return i;
    }
    return -1;
}

void DPDA::Input(std::string machine){
    Machine::Input(machine);

    std::cout << "==============================================================" << std::endl;
    std::cout << "Enter transitions:\nNote:'eps' will be an epsilon/landa transition." << std::endl;
    
    dpda_transitions.assign(
        num_of_states,
        std::vector<std::vector<DPDATransition>>(
            num_of_alphabet + 1,
            std::vector<DPDATransition>(
                num_of_stack_alphabet
            )
        )
    );

    int tmp = num_of_transitions;

    while(tmp > 0){
        std::string start, end, input, top, new_top;

        std::cout << "==============================================================" << std::endl;
        std::cout << "Enter the start state:" << std::endl;
        std::cin >> start;

        while(!state_validation(start)){
            std::cout << "Invalid state. Try again:" << std::endl;
            std::cin >> start;
        }

        std::cout << "Enter the end state:" << std::endl;
        std::cin >> end;

        while(!state_validation(end)){
            std::cout << "Invalid state. Try again:" << std::endl;
            std::cin >> end;
        }

        std::cout << "Enter input (or eps):" << std::endl;
        std::cin >> input;

        while(!alphabet_validation(input)){
            std::cout << "Invalid alphabet symbol. Try again:" << std::endl;
            std::cin >> input;
        }

        std::cout << "Enter required stack top:" << std::endl;
        std::cin >> top;

        while(!stack_validation(top) || top == "eps"){
            std::cout << "Invalid stack symbol. Try again:" << std::endl;
            std::cin >> top;
        }

        std::cout << "Enter stack replacement:" << std::endl;
        std::cin >> new_top;

        while(!stack_validation(new_top)){
            std::cout << "Invalid replacement. Try again:" << std::endl;
            std::cin >> new_top;
        }

        int from = state_index(start);
        int to   = state_index(end);
        int sym;

        if(input == "eps")
            sym = num_of_alphabet;
        else
            sym = alphabet_index(input);

        int s_top = stack_index(top);

        if(from == -1 || to == -1 || sym == -1 || s_top == -1){
            std::cout << "Invalid transition." << std::endl;
            continue;
        }

        if(dpda_transitions[from][sym][s_top].next_state != ""){
            std::cout << "Transition already exists." << std::endl;
            continue;
        }

        int eps_index = num_of_alphabet;
        bool violation = false;

        if(sym == eps_index){
            for(int i = 0; i < num_of_alphabet; i++){
                if(dpda_transitions[from][i][s_top].next_state != ""){
                    std::cout<< "DPDA violation:\nAn epsilon transition cannot coexist with normal transitions for the same (state, stack top)."<< std::endl;
                    violation = true;
                    break;
                }
            }
        }
        else{
            if(dpda_transitions[from][eps_index][s_top].next_state != ""){
                std::cout << "DPDA violation:\nA normal transition cannot coexist with an epsilon transition for the same (state, stack top)." << std::endl;
                violation = true;
            }
        }
        if(violation)
            continue;

        dpda_transitions[from][sym][s_top].next_state = end;
        dpda_transitions[from][sym][s_top].stack_top  = new_top;

        tmp--;
    }

    showOptions opt;
    opt.machine = "dpda";
    opt.dpda_transitions = dpda_transitions; 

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
            if(test == "eps"){
                Run_String("", i+1);
            }
            else{
                Run_String(test, i+1);
            }
            std::cout << std::endl;
        }
    }else{
        Reset();
        DPDA::Input(machine);
    }
}

bool DPDA::Is_Language_Empty(){
    int start = state_index(start_state);
    if(start == -1) return true;
    
    if(Acceptance_mode == "Final State"){
        if(Is_Final(start_state)) return false;
        std::vector<bool> reachable(num_of_states, false);
        std::vector<int> storage = {start};
        reachable[start] = true;
        
        while(!storage.empty()){
            int u = storage.back();
            storage.pop_back();
            
            if(Is_Final(states[u])) return false;
            
            for(int i=0; i<=num_of_alphabet; i++){
                for(int j=0; j<num_of_stack_alphabet; j++){
                    if(dpda_transitions[u][i][j].next_state == "") continue;
                    
                    int v = state_index(dpda_transitions[u][i][j].next_state);
                    if(v != -1 && !reachable[v]){
                        reachable[v] = true;
                        storage.push_back(v);
                    }   
                }
            }
        }
        return true;
    }
    else{ 
        if(Initial_stack_symbol == "eps") return false;

        using Config = std::pair<int, std::vector<std::string>>;
        std::vector<Config> storage;
        storage.push_back({start, {Initial_stack_symbol}});

        int iterations = 0;
        const int MAX_ITERATIONS = 5000; 

        while(!storage.empty() && iterations++ < MAX_ITERATIONS){
            Config cur = storage.back();
            storage.pop_back();

            int u = cur.first;
            if(cur.second.empty()) return false;

            std::string top = cur.second.back();
            int top_idx = stack_index(top);
            if(top_idx == -1) continue;

            for(int i=0; i<=num_of_alphabet; i++){
                const auto& transition = dpda_transitions[u][i][top_idx];
                if(transition.next_state == "") continue;

                Config next = cur;
                next.second.pop_back();

                if(transition.stack_top != "eps"){
                    for(int k = (int)transition.stack_top.size() - 1; k >= 0; k--){
                        next.second.push_back(std::string(1, transition.stack_top[k]));
                    }
                }
                
                if(next.second.empty()) return false; 

                next.first = state_index(transition.next_state);
                storage.push_back(next);
            }
        }
        return true;
    }
}

bool DPDA::Run_String(const std::string& test, int n){
    stack.clear();
    std::cout << "**************************************************************" << std::endl;
    std::cout << n << ") Input string: " << (test.empty() ? "eps" : test) << std::endl;

    int cur = state_index(start_state);
    if(cur == -1){
        std::cout << "Invalid start state." << std::endl;
        return false;
    }

    for(int i = (int)Initial_stack_symbol.size() - 1; i >= 0; i--){
        stack.push_back(Initial_stack_symbol[i]);
    }

    std::string current = start_state;

    auto apply_epsilon = [&]() -> bool {
        std::set<std::string> visited;
        while(true){
            if(stack.empty()) break;

            std::string key = std::to_string(cur) + "|";
            for(char c : stack) key += c;

            if(visited.count(key)){
                std::cout << "Infinite epsilon loop detected." << std::endl;
                return false;
            }
            visited.insert(key);

            char top_char = stack.back();
            std::string top(1, top_char);
            int top_index = stack_index(top);
            if(top_index == -1) return false;

            int eps_index = num_of_alphabet;
            DPDATransition& tr = dpda_transitions[cur][eps_index][top_index];
            if(tr.next_state == "") break;

            std::cout << "[eps] " << current << " -> " << tr.next_state 
                      << " | Stack Action: [" << top << " -> " << tr.stack_top << "]" << std::endl;
            stack.pop_back();

            if(tr.stack_top != "eps"){
                for(int i = (int)tr.stack_top.size() - 1; i >= 0; i--){
                    stack.push_back(tr.stack_top[i]);
                }
            }

            current = tr.next_state;
            cur = state_index(current);
            if(cur == -1) return false;
        }
        return true;
    };

    if(!apply_epsilon()) return false;

    for(char c : test){
        if(stack.empty()){
            std::cout << "Stack became empty before input finished." << std::endl;
            return false;
        }

        std::string sym(1, c);
        int a = alphabet_index(sym);
        if(a == -1){
            std::cout << "Invalid input symbol: " << c << std::endl;
            return false;
        }

        char top_char = stack.back();
        std::string top(1, top_char);
        int top_index = stack_index(top);
        if(top_index == -1) return false;

        DPDATransition& tr = dpda_transitions[cur][a][top_index];
        if(tr.next_state == ""){
            std::cout << "No transition from state " << current << " on input " << c << std::endl;
            return false;
        }

        std::cout << "Read '" << c << "' : " << current << " -> " << tr.next_state 
                  << " | Stack Action: [" << top << " -> " << tr.stack_top << "]" << std::endl;
        stack.pop_back();

        if(tr.stack_top != "eps"){
            for(int i = (int)tr.stack_top.size() - 1; i >= 0; i--){
                stack.push_back(tr.stack_top[i]);
            }
        }

        current = tr.next_state;
        cur = state_index(current);
        if(cur == -1) return false;

        if(!apply_epsilon()) return false;
    }

    if(!apply_epsilon()) return false;

    std::cout << "Final state: " << current << std::endl;
    bool accepted = false;

    if(Acceptance_mode == "Final State"){
        accepted = Is_Final(current);
    }
    else{
        accepted = stack.empty();
    }

    std::cout << "Result: " << (accepted ? "Accepted" : "Rejected") << std::endl;
    std::cout << "**************************************************************" << std::endl;
    return accepted;
}