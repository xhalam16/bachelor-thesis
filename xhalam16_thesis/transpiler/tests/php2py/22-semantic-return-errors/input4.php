<?php
// This test correctly detects if function does not return a value in all code paths


function test(): int
{
    try {
        return 2;
    } catch (Exception) {
        return 1;
    } catch (Exception $e) {
        // missing return
    }
}
