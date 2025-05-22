<?php
// This test checks if semantic can correctly detect returns

function test(): int
{
    if (1 == 1) {
        return 1;
    }
    return 2;
}


function test2(): int
{
    if (1 == 1) {
        return 1;
    } else {
        return 2;
    }
}

function test3(): int
{
    try {
    } finally {
        return 1;
    }
}

function test4(): int
{
    try {
        return 2;
    } catch (Exception $e) {
        return 1;
    }
}

function test5(): int
{
    try {
    } catch (Exception $e) {
        return 1;
    }

    return 2;
}

function test6(): int
{
    try {
    } catch (Exception $e) {
        return 1;
    } catch (Exception $e2) {
        return 1;
    }

    return 2;
}


function test7(): int
{
    try {
        while (true) {
            return 1;
        }

        return 9;
    } catch (Exception $e) {
        return 1;
    } catch (Exception $e2) {
        return 1;
    }
}


function test8(): int
{
    if (1 == 1) {
        while (2 == 2) {
            return 1;
        }

        return 0;
    } else {
        return 2;
    }
}
