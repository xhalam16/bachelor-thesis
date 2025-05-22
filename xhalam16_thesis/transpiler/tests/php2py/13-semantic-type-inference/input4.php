<?php
// This tests invalid polymorphism


class Base
{
    public function __construct() {}
}

class Derived extends Base
{
    public function __construct() {}
}


function onlyBase(Base $b): bool
{
    return true;
}

function onlyDerived(Derived $d): bool
{
    return true;
}

$t = new Base();
$d = new Derived();


onlyBase($t); // This should be fine

onlyBase($d); // This should be fine

// this is error
onlyDerived($t);
