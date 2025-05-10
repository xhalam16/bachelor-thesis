<?php
// This test checks METHOD parameter count

class Test
{
    public function test(int $x, int $y, int $z)
    {
        return $x + $y + $z;
    }

    public function __construct() {}
}


$t = new Test();

// This is ok
$t->test(1, 2, 3);

// This is error - invalid number of arguments
$t->test(1, 2, 4, 5);
