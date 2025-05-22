<?php

// This is a test for the foreach statement in PHP
// Should transpile to for...in statement in Python

$numbers = [1, 2, 3, 4, 5];
$sum = 0;
foreach ($numbers as $number) {
    $sum += $number;

    if ($number / 2 == 0) {
        echo "A";
    } else if ($number * 8 + 90 == 1) {
        echo "B";
    } else {
        echo "C";
    }

    echo "D";
}

// iterate numbers with index
foreach ($numbers as $index => $numberr) {
    echo "index is" . strval($index) . " and number is " . strval($numberr);
}


$dictionary = array(
    "a" => 1,
    "b" => 2,
    "c" => 3
);

foreach ($dictionary as $key => $value) {
    echo "key is" . $key . " and value is " . strval($value);
}


// iterate through dict values
foreach ($dictionary as $valuee) {
    echo "value is" . strval($valuee);
}

$nestedArray = [
    [1, 2, 3],
    [4, 5, 6],
    [7, 8, 9]
];

foreach ($nestedArray as $subArray) {
    foreach ($subArray as $number2) {
        echo $number2;
    }
}
