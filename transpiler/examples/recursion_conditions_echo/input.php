<?php
/*
Thesis example code
Short demo
*/

// ! Nullable + type hints
function factorial(int $n): ?int
{
    # ! Diff comment syntax
    if ($n < 0) {
        return null;
    }
    // Base case
    if ($n == 0 || $n == 1) {
        return 1;
    }

    return $n * factorial($n - 1);
}

// x and y inferred as int
$x = $y = 1 + 3 * 4;

// Type cast needed
// Otherwise: type error
echo "v:" . strval($x) . "\n";

// infered as int or null
$r = factorial($x + 1);
if ($r !== null) {
    echo $r, 'second';
} else {
    echo "Not allowed\n";
}
