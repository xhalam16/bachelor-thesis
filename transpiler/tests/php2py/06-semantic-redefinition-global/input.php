<?php

// This file contains a semantic error: Redefinition due to global keyword
$global_var1 = 1;

function test()
{
    $global_var1 = 4;
    global $global_var1;
    $global_var1 = "2";
}
