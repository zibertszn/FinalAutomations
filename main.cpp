
#include <iostream>
#include <string>
#include <vector>
#include "FiniteAutomaton.h"

void task1() {
    FiniteAutomaton automaton(
        { 0, 1, 2, 3, 4, 5, 6, 7, 8 },
        { '0', '1' },
        0
    );

    for (int state = 0; state < 4; ++state)
        automaton.addFinalState(state);

    automaton.addTransition(0, '0', 1);
    automaton.addTransition(1, '0', 2);
    automaton.addTransition(2, '0', 3);
    automaton.addTransition(3, '0', 8);

    for (int state = 0; state < 4; ++state)
        automaton.addTransition(state, '1', 4);

    automaton.addTransition(4, '0', 5);
    automaton.addTransition(5, '0', 6);
    automaton.addTransition(6, '0', 7);
    automaton.addTransition(7, '0', 8);

    for (int state = 4; state < 8; ++state)
        automaton.addTransition(state, '1', 0);

    automaton.addTransition(8, '0', 8);
    automaton.addTransition(8, '1', 8);

    std::string word;

    std::cout << "Введите слово: ";

    if (!std::getline(std::cin, word))
        return;

    try {
        if (automaton.accepts(word))
            std::cout << "Допускает\n";
        else
            std::cout << "Не допускает\n";
    }
    catch (const std::invalid_argument& e) {
        std::cout << "Ошибка: " << e.what() << '\n';
    }
}

void task2() {

    //НКА 001100
    FiniteAutomaton m1(
        { 0, 1, 2, 3, 4, 5, 6, 7 },
        { '0', '1', '2' },
        0
    );

    m1.addFinalState(7);

    m1.addTransition(0, '0', 1);
    m1.addTransition(0, '1', 0);

    m1.addTransition(1, '0', 2);
    m1.addTransition(1, '1', 0);

    m1.addTransition(2, '0', 6);
    m1.addTransition(2, '1', 3);

    m1.addTransition(3, '0', 1);
    m1.addTransition(3, '1', 4);

    m1.addTransition(4, '0', 5);
    m1.addTransition(4, '1', 0);

    m1.addTransition(5, '0', 7);
    m1.addTransition(5, '1', 0);

    m1.addTransition(6, '0', 2);
    m1.addTransition(6, '0', 6);
    m1.addTransition(6, '1', 3);

    for (int i = 0; i < 7; ++i)
        m1.addTransition(i, '2', 0);

    for (char c : {'0', '1', '2'})
        m1.addTransition(7, c, 7);
    //ДКА 111
    FiniteAutomaton m2(
        { 0, 1, 2, 3, 4, 5 },
        { '0', '1', '2' },
        0
    );

    m2.addFinalState(5);

    m2.addTransition(0, '0', 3);
    m2.addTransition(0, '1', 1);

    m2.addTransition(1, '0', 0);
    m2.addTransition(1, '1', 2);

    m2.addTransition(2, '0', 0);
    m2.addTransition(2, '1', 5);

    m2.addTransition(3, '0', 4);
    m2.addTransition(3, '1', 1);

    m2.addTransition(4, '0', 4);
    m2.addTransition(4, '1', 1);

    for (int i = 0; i < 5; ++i)
        m2.addTransition(i, '2', 0);

    for (char c : {'0', '1', '2'})
        m2.addTransition(5, c, 5);


    std::string s;
    std::cout << "Введите строку: ";

    if (!std::getline(std::cin, s))
        return;

    auto countOccurrences = [&s](const FiniteAutomaton& automaton,
        std::size_t length) {
            std::size_t count = 0;
            if (s.size() < length)
                return count;

            for (std::size_t i = 0; i <= s.size() - length; ++i)
                if (automaton.accepts(s.substr(i, length)))
                    ++count;

            return count;
        };

    std::cout << "001100: " << countOccurrences(m1, 6) << '\n';
    std::cout << "111: " << countOccurrences(m2, 3) << '\n';
}

void task3() {
    // ε-НКА L1 + L2
    FiniteAutomaton nfa(
        { 0, 1 },
        { '0', '1' },
        0
    );

    nfa.addFinalState(1);

    nfa.addEpsilonTransition(0, 1);

    nfa.addTransition(1, '0', 1);
    nfa.addTransition(1, '1', 1);

    // ДКА для L1 ∪ L2
    FiniteAutomaton dfa(
        { 0, 1 },
        { '0', '1' },
        0
    );

    dfa.addFinalState(0);
    dfa.addFinalState(1);

    dfa.addTransition(0, '0', 1);
    dfa.addTransition(0, '1', 1);

    dfa.addTransition(1, '0', 1);
    dfa.addTransition(1, '1', 1);

    std::string word;

    std::cout << "Введите слово: ";

    if (!std::getline(std::cin, word))
        return;

    try {
        std::cout << "НКА: ";

        if (nfa.accepts(word))
            std::cout << "Допускает\n";
        else
            std::cout << "Не допускает\n";

        std::cout << "ДКА: ";

        if (dfa.accepts(word))
            std::cout << "Допускает\n";
        else
            std::cout << "Не допускает\n";
    }
    catch (const std::invalid_argument& e) {
        std::cout << "Ошибка: " << e.what() << '\n';
    }
}

int main() {
    std::setlocale(LC_ALL, "Russian");
    //task1();
    //task2();
    task3();
    return 0;
}
