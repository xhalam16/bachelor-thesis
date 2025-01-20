<Program> ::= <Statement> <Program>
<Program> ::= EOF
<Statement> ::= E | <WhileStatement> | <ForStatement> | <IfStatement> | <SwitchStatement> | <AssignStatement> ; | <FunctionDef> | <TryCatchStatement> | <ThrowStatement> ; | <ClassDef>

<WhileStatement> ::= while (<Condition>)<Block>

<IfStatement> ::= if (<Condition>) <Block> <ElseIfStatement> <ElseStatement>

<ElseIfStatement> ::= else if (<Condition>) <Block> <ElseIfStatement> | E
<ElseStatement> ::= else <Block> | E

<Condition> ::= <Expression>

<Block> ::= <SingleLineStatement> | {<Body>}

<Body> ::= <Statement><Body> | E

<Expression> ::= <Operand> <ExpressionRest>
<ExpressionRest> ::= <BinOperator> <Operand> <ExpressionRest> | E

<Operand> ::=
            <Negation> <Operand> |
            <IncrementDecrement> <Variable> |
            <Variable> <IncrementDecrement> |
            <Variable> |
            <ImmediateValue> |
            (<Expression>) |
            <FunctionCall> | <ObjectAccess> | <ObjectCreation>

<BinOperator> ::= + | - | \* | / | % | == | === | != | < | > | <= | >= | && | || | . | ??
<Negation> ::= !
<IncrementDecrement> ::= ++ | --

<Variable> ::= $<Identifier>
<LValue> ::= <Variable> | <ObjectAccess>

<!-- <Variable> ::= <Variable> <IncrementDecrement> | <IncrementDecrement> <Variable> -->

<FunctionCall> ::= <Identifier>(<Arguments>)
<Arguments> ::= <Expression>, <Arguments>

<FunctionDef> ::= function <Identifier>(<Parameters>) {<Body>}

<Parameters> ::= <Identifier> <ParametersRest> | E

<ParametersRest> ::= ,<Identifier> <ParametersRest> | E

<AssignStatement> ::= <LValue> <Assign> <RValue>
<Assign> ::= = | += | -= | *= | /= | %=
<RValue> ::= <Expression> | <Array>

<Array> ::= <IndexedArray> | <AssociativeArray>
<IndexedArray> ::= [<ArrayElements>]
<AssociativeArray> ::= array(<KeyValuePairs>)

<ArrayElements> ::= <Expression> <ArrayElementsRest>
<ArrayElementsRest> ::= , <Expression> <ArrayElementsRest> | E

<KeyValuePairs> ::= <KeyValuePair> <KeyValuePairsRest>
<KeyValuePairsRest> ::= , <KeyValuePair> <KeyValuePairsRest> | E

<KeyValuePair> ::= <Key> => <Expression>
<Key> ::= String

<ObjectAccess> ::= <Variable>-><Identifier>
<ObjectCreation> ::= new <FunctionCall>

<Identifier> ::= identifier

<ImmediateValue> ::= <Number> | <String> | <Boolean> | <Null> | <Array>

<Number> ::= number
<String> ::= string
<Boolean> ::= true | false
<Null> ::= null

<SingleLineStatement> ::= <Statement>;

<ForStatement> ::= <ForLoop> | <ForEachLoop>

<ForLoop> ::= for (<AssignStatement>;<Condition>;<AssignStatement>) <Block>
<ForEachLoop> ::= foreach (<RValue> as <KeySpec> <Variable>) <Block>
<KeySpec> ::= <Variable> => | E

<ConstantExpression> ::= <ImmediateValue> <ConstantExpressionRest>
<ConstantExpressionRest> ::= <BinOperator> <ImmediateValue> <ConstantExpressionRest> | E

<SwitchStatement> ::= switch (<Expression>) {<Cases>}
<Cases> ::= <Case> <Cases> | E
<Case> ::= case <ConstantExpression>: <Block> | default: <Block>

<TryCatchStatement> ::= try <Block> <CatchOrFinallyStatement>
<CatchOrFinallyStatement> ::= <CatchStatementList> <FinallyStatementOptional> | <FinallyStatement>
<CatchStatementList> ::= <CatchStatement> <CatchStatementList> | E
<FinallyStatementOptional> ::= <FinallyStatement> | E

<CatchStatement> ::= catch (<Variable>) <Block>
<FinallyStatement> ::= finally <Block>


<ThrowStatement> ::= throw <Expression>

<ClassDef> ::= class <ClassName> <Inheritance> {<ClassBody>}

<Inheritance> ::= extends <ClassName> | E

<ClassBody> ::= <ClassStatement><ClassBody> | E

<ClassStatement> ::= <ClassProperty> | <Method> | E

<ClassProperty> ::= <AccessModifier> <Variable> <DefaultValue>;
<DefaultValue> ::= = <ConstantExpression> | E

<Method> ::= <AccessModifier> <FunctionDef>

<AccessModifier> ::= public | private | protected | E

<ClassName> ::= <Identifier>
