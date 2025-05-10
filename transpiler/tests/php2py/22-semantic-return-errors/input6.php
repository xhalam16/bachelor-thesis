<?php
// This test correctly detects if function does not return a value in all code paths


function test(): int
{
    try {
        // Missing return
    } catch (Exception) {
        return 1;
    }
}
