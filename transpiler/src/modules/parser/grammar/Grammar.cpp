#include "parser/grammar/Grammar.hpp"
#include <fstream>
#include <algorithm>
#include <regex>
#include <iostream>

std::vector<std::string> split_outside_quotes(const std::string &str, char delimiter)
{
    std::vector<std::string> result;
    std::string token;
    bool inside_quotes = false;

    for (char ch : str)
    {
        if (ch == '"')
        {
            inside_quotes = !inside_quotes;
            token += ch;
        }
        else if (ch == delimiter && !inside_quotes)
        {
            result.push_back(token);
            token.clear();
        }
        else
        {
            token += ch;
        }
    }
    if (!token.empty())
        result.push_back(token);

    return result;
}

// Helper function to tokenize and format a string
std::vector<std::string> tokenize_and_format(const std::string &input_str)
{
    // Regular expression to capture items inside quotes, angle brackets, or standalone symbols
    // std::regex pattern(R""("([^"]+)"|<([^>]+)>|(\S+))"");
    std::regex pattern("\"([^\"]+)\"|<([^>]+)>|(\\S+)");

    std::smatch match;
    std::vector<std::string> tokens;
    std::string::const_iterator search_start(input_str.cbegin());

    // Iterate over matches and process accordingly
    while (std::regex_search(search_start, input_str.cend(), match, pattern))
    {
        if (match[1].matched)
        {
            // Terminals, remove the quotes
            tokens.push_back(match[1].str());
        }
        else if (match[2].matched)
        {
            // Nonterminals, remove the angle brackets and convert to uppercase
            std::string nonterminal = match[2].str();
            std::transform(nonterminal.begin(), nonterminal.end(), nonterminal.begin(), ::toupper);
            tokens.push_back(nonterminal);
        }
        else if (match[3].matched)
        {
            // Other symbols (like parentheses or any non-whitespace characters)
            tokens.push_back(match[3].str());
        }
        search_start = match.suffix().first;
    }

    return tokens;
}

void strip_whitespace(std::string &str)
{
    str.erase(0, str.find_first_not_of(" \t\n\r"));
    str.erase(str.find_last_not_of(" \t\n\r") + 1);
}

void parse_grammar(std::set<std::string> &terminals,
                   std::set<std::string> &non_terminals,
                   std::vector<Rule> &rules,
                   const std::string &filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        throw std::runtime_error("Could not open file: " + filename);
    }

    std::string line;
    // obtain the grammar components from the file and then delegate to the other constructor

    std::regex nonterminal_pattern("<[^> ]+>");
    std::regex terminal_pattern("\"([^\"]+)");

    while (std::getline(file, line))
    {
        // Strip leading and trailing whitespace (equivalent to strip())
        // line.erase(0, line.find_first_not_of(" \t\n\r"));
        // line.erase(line.find_last_not_of(" \t\n\r") + 1);
        strip_whitespace(line);

        if (line.empty() || line[0] == '#')
        {
            continue; // Skip empty lines or comment lines
        }

        // Match nonterminal (<NONTERMINAL>) and remove it from the right side
        std::smatch matches;
        std::string::const_iterator search_start(line.cbegin());
        while (std::regex_search(search_start, line.cend(), matches, nonterminal_pattern))
        {
            std::string nonterminal = matches[0].str();
            nonterminal = nonterminal.substr(1, nonterminal.size() - 2); // Remove < and >
            if (!nonterminal.empty())
            {
                non_terminals.insert(nonterminal);
            }
            search_start = matches.suffix().first;
        }

        // Process the rule if it contains `::=`
        const std::string delimiter = "::=";
        size_t pos = line.find(delimiter);
        if (pos != std::string::npos)
        {
            std::string left_side = line.substr(0, pos);
            strip_whitespace(left_side);

            std::string right_side_str = line.substr(pos + delimiter.size());
            strip_whitespace(right_side_str);

            // Remove nonterminals from right side
            std::string right_side_str_only_terminals = std::regex_replace(right_side_str, nonterminal_pattern, " ");

            // Find terminals enclosed in quotes (e.g., "a", "b", etc.)
            std::smatch terminal_matches;
            search_start = right_side_str_only_terminals.cbegin();
            while (std::regex_search(search_start, right_side_str_only_terminals.cend(), terminal_matches, terminal_pattern))
            {
                std::string terminal = terminal_matches[1].str(); // Get the captured string inside quotes
                // terminal = terminal.substr(0, terminal.find_last_not_of(" \t") + 1);
                strip_whitespace(terminal);
                if (!terminal.empty())
                {
                    terminals.insert(terminal);
                }
                search_start = terminal_matches.suffix().first;
            }

            // Split by escaped pipe `|` outside quotes
            std::vector<std::string> right_sides = split_outside_quotes(right_side_str, '|');

            for (const auto &r : right_sides)
            {
                std::vector<std::string> tokens = tokenize_and_format(r);
                tokens.erase(std::remove(tokens.begin(), tokens.end(), "E"), tokens.end()); // Assuming `epsilon` is a token
                rules.push_back(Rule(left_side, tokens));
            }
        }
    }
}

// Note: Grammar in that file is expected to be in BNF format
// Nonterminals MUST be enclosed in <>, terminals in ""
// E (without quotes) represents epsilon

Grammar::Grammar(const std::string &filename, const std::string &start_nonterminal)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        throw std::runtime_error("Could not open file: " + filename);
    }

    std::string line;
    // obtain the grammar components from the file and then delegate to the other constructor
    std::set<std::string> terminals;
    std::set<std::string> non_terminals;
    std::vector<Rule> rules;

    parse_grammar(terminals, non_terminals, rules, filename);

    this->T = terminals;
    this->N = non_terminals;
    this->S = start_nonterminal;
    this->R.swap(rules); // this changes the buffers of the two vectors

    this->construct_table_form();
}

Grammar::Grammar(const std::set<std::string> &terminals,
                 const std::set<std::string> &non_terminals,
                 const std::string &start_nonterminal,
                 const std::vector<Rule> &rules) : T(terminals), N(non_terminals), S(start_nonterminal), R(rules)
{
    this->construct_table_form();
}

const std::set<std::string> &Grammar::terminals() const
{
    return this->T;
}

const std::set<std::string> &Grammar::non_terminals() const
{
    return this->N;
}

const std::string &Grammar::start_nonterminal() const
{
    return this->S;
}

const std::vector<Rule> &Grammar::rules() const
{
    return this->R;
}

bool Grammar::is_LL1() const
{
    for (const auto &p : this->table_form)
    {
        const std::map<std::string, std::vector<Rule>> &rules = p.second;

        for (const auto &pair : rules)
        {
            if (pair.second.size() > 1)
            {
                return false;
            }
        }
    }

    return true;
}

const LL1_Table Grammar::get_LL1_table() const
{
    if (!this->is_LL1())
    {
        throw std::runtime_error("Grammar is not LL(1)");
    }

    return LL1_Table(this->table_form);
}

// This is the Empty() operation, which returns a map of grammar symbols and whether they expand to epsilon
std::map<std::string, bool> Grammar::Empty() const
{
    std::map<std::string, bool> result;
    std::set<std::string> all_symbols;

    all_symbols.insert(this->T.begin(), this->T.end());
    all_symbols.insert(this->N.begin(), this->N.end());

    for (const std::string &nonterminal : all_symbols)
    {
        result[nonterminal] = this->empty({nonterminal});
    }

    return result;
}

// This is the First() operation, which returns a map of grammar symbols and their first sets
std::map<std::string, std::set<std::string>> Grammar::First() const
{
    std::map<std::string, std::set<std::string>> result;
    std::set<std::string> all_symbols;

    all_symbols.insert(this->T.begin(), this->T.end());
    all_symbols.insert(this->N.begin(), this->N.end());

    for (const std::string &symbol : all_symbols)
    {
        result[symbol] = this->first({symbol});
    }

    return result;
}

// This is the Follow() operation, which returns a map of nonterminals and their follow sets
std::map<std::string, std::set<std::string>> Grammar::Follow() const
{
    std::map<std::string, std::set<std::string>> follow_set;
    follow_set[this->S].insert("EOF");

    for (const std::string &nonterminal : this->N)
    {
        follow_set[nonterminal] = {};
    }

    for (const Rule &rule : this->R)
    {
        const std::vector<std::string> &rhs = rule.get_rhs();
        const std::string &A = rule.get_lhs();
        for (size_t i = 0; i < rhs.size(); i++)
        {
            const std::string &symbol = rhs[i];
            if (this->is_non_terminal(symbol))
            {
                std::vector<std::string> rest(rhs.begin() + i + 1, rhs.end());

                if (rest.size())
                {
                    std::set<std::string> first_rest = this->first(rest);
                    follow_set[symbol].insert(first_rest.begin(), first_rest.end());
                }

                if (this->empty(rest))
                {
                    follow_set[symbol].insert(follow_set[A].begin(), follow_set[A].end());
                }
            }
        }
    }

    return follow_set;
}

// This is the Predict() operation, which returns a map of rules and their predict sets
std::map<std::string, std::set<std::string>> Grammar::Predict() const
{
    std::map<std::string, std::set<std::string>> predict_set;
    std::map<std::string, std::set<std::string>> follow_set = this->Follow();

    for (const Rule &rule : this->R)
    {
        const std::vector<std::string> &rhs = rule.get_rhs();
        const std::string &A = rule.get_lhs();

        std::string rule_string = rule.to_string();

        predict_set[rule_string] = this->first(rhs);

        if (this->empty(rhs))
        {
            predict_set[rule_string].insert(follow_set[A].begin(), follow_set[A].end());
        }
    }

    return predict_set;
}

// Private helper functions

bool Grammar::is_terminal(const std::string &symbol) const
{
    return this->T.find(symbol) != this->T.end();
}

bool Grammar::is_non_terminal(const std::string &symbol) const
{
    return this->N.find(symbol) != this->N.end();
}

std::vector<const Rule> Grammar::lhs_rules(const std::string &nonterminal) const
{
    std::vector<const Rule> result;
    for (const Rule &rule : this->R)
    {
        if (rule.get_lhs() == nonterminal)
        {
            result.push_back(rule);
        }
    }

    return result;
}

bool Grammar::expands_to_epsilon(const std::string &nonterminal, std::set<std::string> visited) const
{
    if (visited.find(nonterminal) != visited.end())
    {
        // nonterminal is in visited
        return false;
    }

    visited.insert(nonterminal);

    std::vector<const Rule> rules = this->lhs_rules(nonterminal);
    if (std::any_of(rules.begin(), rules.end(), [](const Rule &rule)
                    { return rule.epsilon_rule(); }))
    {
        // If there is a rule A -> ε, then A expands to epsilon
        return true;
    }

    for (const Rule &rule : rules)
    {
        const std::vector<std::string> &rhs = rule.get_rhs();
        if (std::all_of(rhs.begin(), rhs.end(), [this, &visited](const std::string &symbol)
                        { return this->expands_to_epsilon(symbol, visited); }))
        {
            // If all symbols in the rhs expand to epsilon, then A expands to epsilon
            return true;
        }
    }

    return false;
}

bool Grammar::empty(const std::vector<std::string> &string) const
{
    // This is the empty(X) operation, where X is a string under some grammar
    if (string.size() == 0)
    {
        // X is epsilon
        return true;
    }

    const std::string &first = string[0];
    if (is_terminal(first))
    {
        // X is a terminal
        return false;
    }

    if (is_non_terminal(first))
    {
        // X is a non-terminal
        std::vector<std::string> rest(string.begin() + 1, string.end());
        return expands_to_epsilon(first) && empty(rest);
    }

    return false;
}

std::set<std::string> Grammar::first(const std::vector<std::string> &string, std::set<std::string> seen) const
{
    if (string.size() == 0)
    {
        return {};
    }

    const std::string &first = string[0];
    if (is_terminal(first))
    {
        return {first};
    }

    if (is_non_terminal(first))
    {
        seen.insert(first);
        std::vector<const Rule> rules = lhs_rules(first);

        std::set<std::string> result;

        for (const Rule &rule : rules)
        {
            const std::vector<std::string> &rhs = rule.get_rhs();

            std::set<std::string> first_rhs = this->first(rhs, seen);
            result.insert(first_rhs.begin(), first_rhs.end());
        }

        if (this->empty({first}))
        {
            std::vector<std::string> rest(string.begin() + 1, string.end());

            if (rest.size() && seen.find(first) == seen.end())
            {
                // Avoid infinite recursion
                std::set<std::string> first_rest = this->first(rest, seen);
                result.insert(first_rest.begin(), first_rest.end());
            }
        }
    }

    return {};
}

void Grammar::construct_table_form()
{
    std::map<std::string, std::set<std::string>> predict_set = this->Predict();

    for (const Rule &rule : this->R)
    {
        const std::string &A = rule.get_lhs();
        const std::vector<std::string> &rhs = rule.get_rhs();
        std::set<std::string> predict = predict_set[rule.to_string()];

        for (const std::string &a : predict)
        {
            this->table_form[A][a].push_back(rule);
        }
    }
}
