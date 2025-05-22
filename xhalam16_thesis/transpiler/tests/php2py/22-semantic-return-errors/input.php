<?php
// This test correctly detects if function does not return a value in all code paths

// return after if missing
function test(): int
{
    if (1 == 1) {
        return 1;
    }
    // Missing return statement here
    // return 2;
}
