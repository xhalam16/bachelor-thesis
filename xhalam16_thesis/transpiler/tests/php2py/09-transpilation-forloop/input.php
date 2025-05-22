<?php
// This test checks for correct for -> while transpilation

// Basic for loop
for ($i = 0; $i < 10; $i++) {
    echo $i;
}


// Nested for loop
for ($ii = 0; $ii < 10; $ii++) {
    for ($j = 0; $j < 10; $j++) {
        echo $i + $j;
    }
}


// For loop no init
for (; $i < 10; $i++) {
    echo $i;
}


// For loop no increment
for ($kk = 0; $kk < 10;) {
    echo $i;
}

// For loop no condition
for ($jj = 0;; $jj++) {
    echo $i;
}


// For loop with nothing 
for (;;) {
    echo 3;
}


for ($iii = 0; $iii < 3; $iii++) {

    if (true) {
        echo "This is the if block";
    } else if (false) {
        echo "This is the elseif block";
    } else {
        echo "This is the else block";
    }
}
