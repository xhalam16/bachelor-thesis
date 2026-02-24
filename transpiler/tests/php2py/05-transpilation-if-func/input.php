<?php
// This file contains some general PHP code that will be transpiled to Python.

$x = 5;
$y = 10;
$global_var1 = 20;
$global_var2 = 30;

function add(int $a, int $b): int
{
    global $global_var1, $global_var2;
    $global_var1 = 50;
    echo "global var2 is: " . strval($global_var2) . "\n";
    return $a + $b;
}

$r = add($x, $y);
if ($r > 10) {
    echo "The result is greater than 10.";
} else {
    echo "The result is 10 or less.";
}

// This is a comment
/*
This is a multi-line comment
*/
