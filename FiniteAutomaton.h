#pragma once

#include <string>
#include <map>
#include <set>
#include <stack>
#include <stdexcept>
#include <utility>

class FiniteAutomaton {
private:
    std::set<int> states;
    std::set<char> alphabet;
    int initialState;
    std::set<int> finalStates;

    std::map<std::pair<int, char>, std::set<int>> transitions;
    std::map<int, std::set<int>> epsilonTransitions;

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
        : states(states), alphabet(alphabet),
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

    void addEpsilonTransition(int from, int to) {
        checkState(from);
        checkState(to);
        epsilonTransitions[from].insert(to);
    }

    bool isValidWord(const std::string& word) const {
        for (char symbol : word) {
            if (!alphabet.count(symbol))
                return false;
        }
        return true;
    }

    std::set<int> epsilonClosure(
        const std::set<int>& initialStates) const {
        std::set<int> closure = initialStates;
        std::stack<int> pending;

        for (int state : initialStates) {
            checkState(state);
            pending.push(state);
        }

        while (!pending.empty()) {
            int state = pending.top();
            pending.pop();
            auto it = epsilonTransitions.find(state);

            if (it != epsilonTransitions.end()) {
                for (int nextState : it->second) {
                    if (!closure.count(nextState)) {
                        closure.insert(nextState);
                        pending.push(nextState);
                    }
                }
            }
        }
        return closure;
    }

    bool accepts(const std::string& word) const {
        if (!isValidWord(word))
            throw std::invalid_argument("Word contains unknown symbols");

        std::set<int> currentStates = epsilonClosure({initialState});

        for (char symbol : word) {
            std::set<int> nextStates;
            for (int state : currentStates) {
                auto it = transitions.find({state, symbol});
                if (it != transitions.end()) {
                    for (int nextState : it->second) {
                        nextStates.insert(nextState);
                    }
                }
            }
            currentStates = epsilonClosure(nextStates);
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
