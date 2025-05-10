<?php
// This file contains ALLOWED type conversions
// in Sub(PHP)





// bool, int, float and null are implictly convertible to string
$b = 3 || 4.0 || null || false;


$r2 = 3 + 3.0;


$con = "abc" . "def";


// bitwise operators require leftside numeric and rightside integer
$ok = 3.0 | 3;
$ok2 = 3 | 3;
$ok3 = 3.0 & 3;

// this is also valid as implicitly convertible to bool
$i = !3.0;
$b = !3 && !4.0 && !null && !false;

// relational operators compatibility:
// int op int
// int op float
// float op int
// float op float
// string op string
// this is ok
$r1 = 3 < 3.0;
$r11 = 3 > 3.0;

$r3 = "abcd" <= "abcde";
$rr = 3.0 >= 3.0;
$rr2 = 3.0 <= 3;

// this would fail
// $r4 = 3 < "abc"; 

// increment/decrement requires numeric
$integer = 3;
$double = 3.0;

$ok_preinc_integer = ++$integer;
$ok_postinc_integer = $integer++;
$ok_predec_integer = --$integer;
$ok_postdec_integer = $integer--;

// double version
$ok_preinc_double = ++$double;
$ok_postinc_double = $double++;
$ok_predec_double = --$double;
$ok_postdec_double = $double--;

// unary plus minus
$unary_plus_int = +3;
$unary_plus_int2 = +$integer;

$unary_plus_float = +3.0;
$unary_plus_float2 = +$double;

$unary_minus_int = -3;
$unary_minus_int2 = -$integer;

$unary_minus_float = -3.0;
$unary_minus_float2 = -$double;
