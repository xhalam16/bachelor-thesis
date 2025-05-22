<?php
// subtest for semantic error

class A
{

    public function foo(): int
    {
        return 1;
    }
    public function __construct() {}
}


$a = new A();
// Semantic error: ValueError, $a->foo() is not assignable
$a->foo() = 3;
