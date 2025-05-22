<?php
// This test checks the correct transpilation of nested constructs

// Nested if-else
$a = $b = $c = $d = 0;

if ($a > $b) {
    if ($c > $d) {
        echo "A is greater than B and C is greater than D";
    } else if ($c == $d) {
        echo "A is greater than B and C is equal to D";
    } else {
        echo "A is greater than B but C is not greater than D";
    }
} else if ($a == $b) {
    echo "Nested A is equal to B";
} else {
    if ($c > $d) {
        echo "A is not greater than B but C is greater than D";
    } else {
        echo "A is not greater than B and C is not greater than D";
    }
}

// Nested while
while (true) {
    while (false) {
        echo "A is greater than B and C is greater than D";
        break;
    }
    if (1 == 1) {
        echo "A is equal to B";
    } else {
        echo "A is not equal to B";
    }

    continue;
}
