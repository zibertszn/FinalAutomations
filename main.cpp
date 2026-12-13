
#include <iostream>
#include <string>
#include <map>
#include <set>
#include <stdexcept>
#include <utility>

class FiniteAutomaton {
private:
    std::set<int> states;
    std::set<char> alphabet;
    int initialState;

    std::set<int> finalStates;
    std::map<std::pair<int, char>, std::set<int>> transitions;

    void checkState(int state) const {
        if (!states.count(state))
            throw std::invalid_argument("Unknown state");
    }

    void checkSymbol(char symbol) const {
        if (!alphabet.count(symbol))
            throw std::invalid_argument("Unknown symbol");
    }

public:
    FiniteAutomaton(const std::set<int>& states,
        const std::set<char>& alphabet,
        int initialState)
        : states(states),
        alphabet(alphabet),
        initialState(initialState) {
        checkState(initialState);
    }

    void addFinalState(int state) {
        checkState(state);
        finalStates.insert(state);
    }

    void addTransition(int from, char symbol, int to) {
        checkState(from);
        checkState(to);
        checkSymbol(symbol);

        transitions[{from, symbol}].insert(to);
    }

    bool isDeterministic() const {
        for (const auto& [key, targets] : transitions) {
            if (targets.size() > 1)
                return false;
        }

        return true;
    }


    bool isDFA() const {
        for (const auto& [key, targets] : transitions) {
            if (targets.size() > 1)
                return false;
        }

        return true;
    }

    bool accepts(const std::string& word) const {
        std::set<int> currentStates = { initialState };

        for (char symbol : word) {
            if (!alphabet.count(symbol))
                return false;

            std::set<int> nextStates;

            for (int state : currentStates) {
                auto it = transitions.find({ state, symbol });

                if (it != transitions.end()) {
                    for (int nextState : it->second) {
                        nextStates.insert(nextState);
                    }
                }
            }

            currentStates = std::move(nextStates);

            if (currentStates.empty())
                return false;
        }

        for (int state : currentStates) {
            if (finalStates.count(state))
                return true;
        }

        return false;
    }

  
};

int main() {
    std::setlocale(LC_ALL, "Russian");
    FiniteAutomaton dfa({ 0, 1 }, { '0', '1' }, 0);

    dfa.addFinalState(1);

    dfa.addTransition(0, '0', 0);
    dfa.addTransition(0, '1', 1);
    dfa.addTransition(1, '0', 0);
    dfa.addTransition(1, '1', 1);
    dfa.addTransition(1, '1', 1);

    FiniteAutomaton nfa({ 0, 1, 2 }, { '0', '1' }, 0);

    nfa.addFinalState(2);

    nfa.addTransition(0, '0', 0);
    nfa.addTransition(0, '1', 0);
    nfa.addTransition(0, '1', 1);
    nfa.addTransition(1, '0', 2);

    
    for (std::string word : {"101", "110", "111", "100", "", "qwe"}) {
        std::cout << std::boolalpha << '"' << word << '"'
            << " заканчивается на 1 " << dfa.accepts(word)
            << " на 10 " << nfa.accepts(word)
            << '\n';
    }

    return 0;
}
