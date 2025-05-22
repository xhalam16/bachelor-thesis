<?php
// This test checks that the transpiler correctly handles expressions
function v(int $x): int
{
    return $x;
}

class A
{
    public int $a;

    public function __construct()
    {
        $this->a = 1;
    }

    public function getA(): int
    {
        return $this->a;
    }
}

class B
{
    public int $x;

    public array $arr;

    public array $assoc;

    public A $a;

    public function __construct(int $x)
    {
        $this->x = $x;
        $this->arr = [1, 2, 3, 4];
        $this->assoc = array(
            'a' => 1,
            'b' => 2,
            'c' => 3
        );
        $this->a = new A();
    }

    public function getX(): int
    {
        return $this->x;
    }
}

$b = new B(1);


// Basic literal
$x = 1;

// Basic variable
$y = $x;

// Chained assignment
$z = $y = $x;

// +=
$z += 1;

// -=
$z -= 1;

// *=
$z *= 2;

// /=
$z /= 2;

// intdiv
$z = intdiv($z, 2);

// array element assignment
$arr = [1, 2, 3, 4];
$o = $arr[0];

// writing into array element
$arr[0] = 5;

// assigning function result
$p = v($x);

// asigning class property
$z = $b->x;

// assigning class method result
$z = $b->getX();

// complex expressions
$z = $x + $y * $z - $o / $p;

// complex expressions with parentheses
$z = ($x + $y) * ($z - $o) / $p;

// complex expressions with multiple operators
$z = $x + $y * $z - $o / $p + ($x - $y) * ($z + $o) / $p;

// expressions containing array elements and function calls
$q = v($x) + $y * $z - $o / $p + ($x - $y) * ($z + $o) / $p;



$arr[0] = 42;

$r = $b->getX() + 3;

$ggg = $b->x + 3;

$ff = $b->arr[0] - 32;

$p = $b->assoc['a'] * 3;

$tt = $b->x++;


$kl = $b->assoc['a'] * 3 + $b->assoc['b'] * 4 - $b->assoc['c'] / 2;

// Increment decrement and complex chained assignment

$t = $ggg++ + --$r + 9 * ++$q - $z--;

$a = $ff += 1;

// longer object chains
$a = $b->a->getA();

$z = $b->a->a;
