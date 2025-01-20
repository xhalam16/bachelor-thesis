<Program> ::= <StatementList> | EOF

<StatementList> ::= <Statement> <StatementListRest>

<StatementListRest> ::= EOL <StatementList> | E

<Statement> ::= E | <WhileStatement> | <ForStatement> | <IfStatement> | <AssignStatement> | <FunctionDef> | <TryExceptStatement> | <RaiseStatement> | <ClassDef>

<WhileStatement> ::= while <Condition> : EOL <Body>

<Body> ::= <StatementList> | pass

<Condition> ::= <Expression> | ( <Expression> )

<Expression> ::= <Operand> <ExpressionRest>
<ExpressionRest> ::= <BinOperator> <Operand> <ExpressionRest> | E

<Operand> ::= <Negation> <Operand> | <Variable> | <ImmediateValue> | (<Expression>) |       <FunctionCall> | <ObjectAccess> | <ObjectCreation>

<BinOperator> ::= + | - | * | / | // | % | == | != | < | > | <= | >= | and | or
<Negation> ::= not

<Variable> ::= <Identifier>
<LValue> ::= <Variable> | <ObjectAccess>

<FunctionCall> ::= <Identifier>(<Arguments>)
<Arguments> ::= <Expression> , <Arguments> | <Expression>

<FunctionDef> ::= def <Identifier>(<Parameters>) : EOL <Body>

<Parameters> ::= <Identifier> <ParametersRest> | E

<ParametersRest> ::= , <Identifier> <ParametersRest> | E

<AssignStatement> ::= <LValue> <Assign> <RValue>
<Assign> ::= = | += | -= | *= | /= | %=
<RValue> ::= <Expression> | <List> | <Dictionary>

<List> ::= [ <ListElements> ]
<ListElements> ::= <Expression> <ListElementsRest>
<ListElementsRest> ::= , <Expression> <ListElementsRest> | E

<Dictionary> ::= { <KeyValuePairs> }
<KeyValuePairs> ::= <KeyValuePair> <KeyValuePairsRest>
<KeyValuePairsRest> ::= , <KeyValuePair> <KeyValuePairsRest> | E
<KeyValuePair> ::= <Key> : <Expression>
<Key> ::= String

<ObjectAccess> ::= <Variable> . <Identifier>
<ObjectCreation> ::= <FunctionCall>

<Identifier> ::= identifier

<ImmediateValue> ::= <Number> | <String> | <Boolean> | <None> | <Array>
<Number> ::= number
<String> ::= string
<Boolean> ::= true | false
<None> ::= None

<ForStatement> ::= for <Identifier> in <Expression>: EOL <Body>

<IfStatement> ::= if <Condition> : EOL <Body> <ElseIfStatement> <ElseStatement>
<ElseIfStatement> ::= elif <Condition> : EOL <Body> <ElseIfStatement> | E
<ElseStatement> ::= else: EOL <Body> | E

<TryExceptStatement> ::= try: EOL <Body> <ExceptOrFinallyStatement>
<ExceptOrFinallyStatement> ::= <ExceptStatementList> <FinallyStatementOptional> | <FinallyStatement>
<ExceptStatementList> ::= <ExceptStatement> <ExceptStatementList> | E
<FinallyStatementOptional> ::= <FinallyStatement> | E


<ExceptStatement> ::= except <Identifier> : EOL <Body>
<FinallyStatement> ::= finally : EOL <Body>

<RaiseStatement> ::= raise <Expression>

<ClassDef> ::= class <ClassName><Inheritance>: EOL <ClassBody>
<Inheritance> ::= ( <Identifier> ) | E

<ClassBody> ::= <ClassStatementList> | pass
<ClassStatementList> ::= <ClassStatement> <ClassStatementListRest>
<ClassStatementListRest> ::= EOL <ClassStatementList> | E

<ClassStatement> ::= <MethodDef>

<MethodDef> ::= <FunctionDef>

<ClassName> ::= <Identifier>










