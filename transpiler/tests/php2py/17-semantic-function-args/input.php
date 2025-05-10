<?php
// This test checks the function parameter count

function test(int $x, int $y, int $z)
{
    return $x + $y + $z;
}


function test2(int $x, int $y, int $z)
{
    return $x + $y + $z;
}


// This is ok
test(1, 2, 3);

// This is error - invalid number of arguments
test(1, 2);
