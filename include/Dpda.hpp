#ifndef DPDA_HPP
#define DPDA_HPP

#include "Machine.hpp"

class DPDA : public Machine{
    private:
        std::vector<std::vector<std::vector<DPDATransition>>> dpda_transitions;
        void Reset() override;
        int stack_index(const std::string& name);
        bool Is_Language_Empty();
        bool Run_String(const std::string& test, int n);
        void print_stack();
    public:
        DPDA();
        void Input(std::string machine) override;   
};

#endif