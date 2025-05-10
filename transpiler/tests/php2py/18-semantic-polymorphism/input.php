<?php
// This test checks polymorphic assignment 


class B
{
    public function __construct()
    {
        echo "B\n";
    }
}

class C extends B
{
    public function __construct()
    {
        echo "C\n";
    }
}

class MyException extends Exception
{
    public function __construct()
    {
        echo "MyException\n";
    }
}


$b = new B();
$c = new C();

function takeB(B $b)
{
    echo "takeB\n";
}

// this is ok
takeB($b);

// this is also ok
takeB($c);

try {
    throw new MyException();
} catch (MyException $e) {
    echo "Caught MyException\n";
} catch (Exception $e2) {
    echo "Caught Exception\n";
} finally {
    echo "Finally\n";
}
