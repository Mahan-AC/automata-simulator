#include <iostream>
#include "Dfa.hpp"
#include "Dpda.hpp"

int Start(){
    int choice;
    std::cout << "==============================================================" << std::endl;
    std::cout << "Hi\nChoose your finite state machine: \n[1]DFA \n[2]DPDA\n[0]Exit" << std::endl;
    std::cout << "==============================================================" << std::endl;
    std::cin >> choice;
    while(std::cin.fail() || (choice != 1 && choice != 2 && choice != 0)){
        std::cin.clear(); 
        std::cin.ignore(1000, '\n'); 
        std::cout << "==============================================================" << std::endl;
        std::cout << "Invalid input.\nPlease try again:" << std::endl;
        std::cout << "==============================================================" << std::endl;
        std::cin >> choice;
    }
    return choice;
}

int main(){
    int s = Start();
    if(s == 1){
        DFA dfa;
        dfa.Input("dfa");
    }
    else if(s == 2){
        DPDA dpda;
        dpda.Input("dpda");
    }
    return 0;
}