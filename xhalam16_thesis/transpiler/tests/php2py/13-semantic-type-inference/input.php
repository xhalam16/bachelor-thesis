<?php
// This test checks if semantic analyzer can correctly detect type errors

class B
{
    public function __construct() {}

    public function foo(): int
    {
        return 1;
    }
}

function getB(): ?B
{
    return new B();
}

function foo(string $a, int $b): ?int
{
    return null;
}

function onlyInt(int $a): int
{
    return $a;
}

// This gets inferred as int
$x = 1;


$int_or_null = foo('foo', $x);

// This should be a warning, as int_or_null CAN be null
// But stil not an error, as there is atlest one path where it is not null
onlyInt($int_or_null);

function wantArray(array $a): void
{
    // do something
}

$indexedArray = [1, 2, 3];
$associativeArray = array('a' => 1, 'b' => 2);

// Both of these should be valid
wantArray($indexedArray);
wantArray($associativeArray);

$x = getB();

// This should be a warning, as $x can be null
$x->foo();

$y = null;

// This is an error, as $y is null
$y->foo();
