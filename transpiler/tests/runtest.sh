#!/usr/bin/env bash

# This script runs the transpiler tests for both PHP to Python and Python to PHP.
# Author: Marek Halamka
# Part of practical bachelor thesis
# Date: May 2025

# Usage: ./runtest.sh <fromLanguageFlag> [<test_num>]
# fromLanguageFlag: php or py or all
# test_num: optional, specify a test number to run a specific test, cannot be used with 'all'

program_executable_path="./phpy_transpiler"

folderNumber() {
    num=$1

    if [ -n "$num" ]; then
        if [ "$num" -lt 10 ]; then
            echo "0$num"
        else
            echo "$num"
        fi
    else
        echo "00"
    fi
}

makebold() {
    echo "\033[1m$1\033[0m"
}

makeerror() {
    echo "\033[31m$1\033[0m"
}

makesuccess() {
    echo "\033[32m$1\033[0m"
}

printpass() {
    echo -e "Test $(makebold $1) $(makesuccess "PASS")"
}

printerror() {
    echo -e "Test $(makebold $1) $(makeerror "FAIL"), $2"
}

compare_files() {
    local file1="$1"
    local file2="$2"

    local cleaned1
    local cleaned2

    cleaned1=$(mktemp)
    cleaned2=$(mktemp)

    # Remove only empty lines (including lines with only spaces/tabs)
    grep -v '^[[:space:]]*$' "$file1" >"$cleaned1"
    grep -v '^[[:space:]]*$' "$file2" >"$cleaned2"

    if diff -u "$cleaned1" "$cleaned2"; then
        rm "$cleaned1" "$cleaned2"
        return 0
    else
        rm "$cleaned1" "$cleaned2"
        return 1
    fi
}

runTest() {
    local folder=$1
    local input_files_count=$(find "$folder" -type f -name "input*.*" | wc -l)
    local direction=$(find "$folder" -type f -name "input*.*" | head -n 1)
    local extension="${direction##*.}"
    # local input_file="$folder/input.$extension"
    local expected_code=0
    if [[ -f "$folder/expected_code" ]]; then
        expected_code=$(<"$folder/expected_code")
    fi
    local passed=0

    for i in $(seq 1 $input_files_count); do

        if [ $i -ne 1 ]; then
            input_file="$folder/input$i.$extension"
        else
            input_file="$folder/input.$extension"
        fi

        local output_file="$folder/output$i"
        local args="-i $input_file -o $output_file"

        # Run transpiler and check return code
        $program_executable_path $args >"$folder/log" 2>&1
        local rc=$?
        if [ $rc -ne $expected_code ]; then
            printerror "$folder" "Transpiler returned $rc, expected $expected_code, at $input_file"
            return 1
        fi
        if [ $rc -eq 0 ]; then
            if ! compare_files "$output_file" "$folder/expected_output"; then
                printerror "$folder" "Output does not match expected output, at $input_file"
                return 1
            fi

            rm "$output_file"
        fi

        passed=$((passed + 1))
    done

    if [ $passed -eq $input_files_count ]; then
        printpass "$folder"
    fi
    # Clean up
    rm "$folder/log"

}

if [ "$#" -lt 1 ]; then
    echo "Usage: $0 <fromLanguageFlag> [<test_num>]"
    echo "fromLanguageFlag: php or py or all"
    echo "test_num: optional, specify a test number to run a specific test"
    exit 1
fi

fromLanguageFlag=$1
testNum=$2
if [ "$fromLanguageFlag" != "php" ] && [ "$fromLanguageFlag" != "python" ] && [ "$fromLanguageFlag" != "all" ]; then
    echo "Invalid fromLanguageFlag. Use 'php', 'python', or 'all'."
    exit 1
fi

if [ "$fromLanguageFlag" == "python" ]; then
    folder="tests/py2php"
elif [ "$fromLanguageFlag" == "php" ]; then
    folder="tests/php2py"
elif [ "$fromLanguageFlag" == "all" ]; then
    if [ -n "$testNum" ]; then
        echo "Error: Cannot specify testNum when fromLanguageFlag is 'all'"
        exit 1
    fi
fi

if [ "$fromLanguageFlag" == "all" ]; then
    folders_php=($(find "tests/php2py" -maxdepth 1 -mindepth 1 -type d | sort))
    folders_py=($(find "tests/py2php" -maxdepth 1 -mindepth 1 -type d | sort))
    folders=("${folders_php[@]}" "${folders_py[@]}")
else
    if [ -n "$testNum" ]; then
        pattern="$(folderNumber "$testNum")-*"
        folders=($(find "$folder" -maxdepth 1 -type d -name "$pattern" | sort))
    else
        folders=($(find "$folder" -maxdepth 1 -mindepth 1 -type d | sort))
    fi
fi

if [ ${#folders[@]} -eq 0 ]; then
    echo "No test folders found."
    exit 1
fi

echo "Running tests for language: $fromLanguageFlag"
passed=0
failed=0
for f in "${folders[@]}"; do
    folderName=$(basename "$f")
    if runTest "$f"; then
        ((passed++))
    else
        ((failed++))
    fi

done

echo "-------------------------------------"

passedPercent=$((100 * passed / (passed + failed)))
if [ "$passedPercent" -eq 100 ]; then
    passedPercentStr=$(makesuccess "$passedPercent%")
else
    passedPercentStr=$(makeerror "$passedPercent%")
fi

echo -e "$(makebold Total): $((passed + failed))"
echo -e "$(makesuccess Passed:) $(makebold $passed) ($passedPercentStr)"
echo -e "$(makeerror Failed:) $(makebold $failed)"
