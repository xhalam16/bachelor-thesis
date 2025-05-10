<?php
// This test correctly detects if function does not return a value in all code paths

// return after if missing
function test(): int
{
    if (1 == 1) {
        return 1;
    } else if (1 == 2) {
        return 2;
    } else if (1 == 2) {
        return 4;
    } else if (1 == 2) {
        // Missing return statement here
    } else {
        return 5;
    }
    // Missing return statement here
}
