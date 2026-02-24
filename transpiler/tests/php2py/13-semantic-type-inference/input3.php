<?php
// This test checks METHOD correct param typing

class Test
{
    public function test(int $x, float $y, string $z, array $a, null $b) {}

    public function __construct() {}
}


$t = new Test();

// This is ok
$t->test(1, 2.0, "3", [1, 2, 3], null);

// This is error - invalid type int not assignable to string
$t->test(1, 2.0, 32, [1, 2, 3], null);
