<?php
class Base
{

    public function __construct() {}
}


class Derived extends Base
{

    // NO constructor
}

// This is fine
$x = new Base();

// This is NOT fine
$d = new Derived();
