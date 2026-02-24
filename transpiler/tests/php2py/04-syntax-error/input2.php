<?php 
// This subtest contains a syntax error

class X {
    public function __construct()
    {
        $this->a = 1;
        $this->b = 2;
        $this->c = 3;
    }
// Missing closing brace
?>
