45
<?php

class BaseTest
{
    public string $publicBaseProperty;
    protected string $protectedBaseProperty;
    private string $privateProperty;

    public function __construct()
    {
        $this->publicBaseProperty = "publicBaseProperty";
        $this->protectedBaseProperty = "protectedBaseProperty";
        $this->privateProperty = "privateProperty";
    }

    public function getPublicBaseProperty(): string
    {
        return $this->publicBaseProperty;
    }

    public function getProtectedBaseProperty(): string
    {
        return $this->protectedBaseProperty;
    }

    public function getPrivateProperty(): string
    {
        // this is ok
        return $this->privateProperty;
    }
}

class ChildTest extends BaseTest
{

    public function __construct() {}

    public function gg(): string
    {
        return $this->publicBaseProperty;
    }

    public function ff(): string
    {
        return $this->protectedBaseProperty;
    }

    public function dd(): string
    {
        // !!!! This should not work !!!!
        return $this->privateProperty;
    }
}


$b = new BaseTest();

echo $b->getPublicBaseProperty();
echo $b->publicBaseProperty; // publicBaseProperty

// this will not work
// echo $b->privateProperty;
