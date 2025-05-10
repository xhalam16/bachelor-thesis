<?php
// Following code demonstrates the use of a class and exception handling
class MyException extends Exception
{
    protected string $message;
    public function __construct(string $message)
    {
        // Normally, we would call the parent constructor
        // But sub(PHP) does not support it (yet)
        $this->message = $message;
    }

    public function customGetMessage(): string
    {
        return $this->message;
    }
}

class Person
{
    private string $name;
    public function __construct(string $name)
    {
        $this->name = $name;
    }

    public function riskyOperation(): void
    {
        throw new MyException("This is a risky operation");
    }

    private function myPrivateMethod(): void
    {
        echo "This is a private method";
    }

    protected function myProtectedMethod(): void
    {
        echo "This is a protected method";
    }

    public function callBoth(): void
    {
        $this->myPrivateMethod();
        $this->myProtectedMethod();
    }
}

// p gets infered as Person
$p = new Person("John Doe");
try {
    $p->riskyOperation();
} catch (MyException $e) {
    echo $e->customGetMessage();
} catch (Exception) {
    echo "This is a fallthrough";
} finally {
    echo "Finally block executed.";
}
