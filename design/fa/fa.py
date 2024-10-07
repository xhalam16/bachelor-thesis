from automata.fa.dfa import DFA

from visual_automata.fa.dfa import VisualDFA

dfa = VisualDFA(
    states={'S', 'DOL', 'VAR', 'SEMI', 'LBR', 'RBR', 'KW', 'INT'},
    input_symbols={'white space', '$', ';', '{', '}', 'EOL', 'letter', 'digit'}, 
    transitions={
        'S': {'white space': 'S', 'EOL': 'S', '$': 'DOL', ';': 'SEMI', '{': 'LBR', '}': 'RBR', 'letter': 'KW', 'digit': 'INT'},
        'DOL': {'letter': 'VAR'},
        'VAR': {'letter': 'VAR', 'digit': 'VAR'},
        'SEMI': {},
        'LBR': {},
        'RBR': {},
        'KW': {'letter': 'KW'},
        'INT': {'digit': 'INT'},
        
    },
    initial_state='S',
    final_states={'VAR', 'SEMI', 'LBR', 'RBR', 'KW', 'INT'}
)



print(dfa.show_diagram())
