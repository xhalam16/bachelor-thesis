<?php
// This test correctly checks the transpilation of complex conditions


$x = 1;
$y = 2;


if (($x == 1 && $y == 2) || $x == 3 && ++$y == 4) {
} else if ($z = $x + $y) {
    echo "z = " . strval($z);
} else if ($x !== $y) {
} else if ($x === $y) {
} else if ($x <= $y) {
} else if ($x >= $y) {
} else if ($x < $y) {
} else if ($x > $y) {
} else if ($x != $y) {
} else if ($x += 1) {
} else if ($x & 10) {
} else if ($y | 10) {
} else if ($x | $y) {
} else if ($x & $y) {
}
