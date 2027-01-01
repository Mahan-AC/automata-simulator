#ifndef DFA_HPP
#define DFA_HPP

#include "Machine.hpp"

class DFA : public Machine{
    private:
        std::vector<std::vector<std::string>> transitions;
        std::vector<std::string> unreachable_states;
        std::vector<std::string> dead_states;
        void Reset() override;
        bool Is_Language_Empty();
        void Unreachable_States();
        void Dead_States();
        void Making_Dead();
        bool Run_String(const std::string& test, int n);
    public:
        DFA();
        void Input(std::string machine) override;
};

#endif