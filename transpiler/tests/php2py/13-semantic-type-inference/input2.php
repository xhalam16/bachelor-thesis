<?php
// This test checks the function checks parameter types

function test(int $x, float $y, string $z, array $a, null $b) {}


// This is ok
test(1, 2.0, "3", [1, 2, 3], null);


// This is error - cannot assign int to null
test(1, 2.0, "3", [1, 2, 3], 4);
