<?php

class Base
{
    public int $x;

    protected string $s;

    public function __construct() {}
}


class Derived extends Base
{

    private int $y;

    protected string $g;

    public string $h;

    public function __construct(int $x, int $y)
    {
        // Here should NOT be : type in Python
        $this->x = $x;
        $this->s = "Hello";

        // ONly here should be : type in Python
        $this->y = $y;
        $this->g = "World";
        $this->h = "!";
    }
}
