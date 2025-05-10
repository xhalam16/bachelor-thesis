<?php

// Another subtest for semantic error
function foo(): int
{
    return 1;
}

// Semantic error: ValueError, foo() is not assignable
foo() = 3;
