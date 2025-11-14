#!/bin/bash

# Directories
SAMPLE_TEST_INPUT_DIR=./sample/input
SAMPLE_TEST_EXPECTED_DIR=./sample/expected
SAMPLE_TEST_OUTPUT_DIR=./sample/output

BUILD_DIR=./outDebug
HASH_APP=$BUILD_DIR/better-hash-table-app
BLOOM_APP=$BUILD_DIR/bloom-filter-app
PALIN_APP=$BUILD_DIR/palindrome-protocol-app
FIREWALL_APP=$BUILD_DIR/prob-firewall-app

# Clean old outputs
if [[ -d $SAMPLE_TEST_OUTPUT_DIR ]]; then
    rm -rf $SAMPLE_TEST_OUTPUT_DIR
fi
mkdir -p $SAMPLE_TEST_OUTPUT_DIR

# ------------------------------
# Run Hash Table Tests
# ------------------------------
NUM_HASH_TESTS=1
NUM_PASSED_HASH_TESTS=0
if [ -f $HASH_APP ]; then
    OUTFILE=$SAMPLE_TEST_OUTPUT_DIR/hash_table.txt
    $HASH_APP > $OUTFILE
    diff -ZB $OUTFILE $SAMPLE_TEST_EXPECTED_DIR/hash_table.txt >/dev/null 2>&1
    status=$?
    if [ "$status" == "0" ]; then
        NUM_PASSED_HASH_TESTS=$((NUM_PASSED_HASH_TESTS + 1))
        echo "Passed Hash Table test"
    else
        echo "Failed Hash Table test"
    fi
fi

# ------------------------------
# Run Bloom Filter Tests
# ------------------------------
NUM_BLOOM_TESTS=1
NUM_PASSED_BLOOM_TESTS=0
if [ -f $BLOOM_APP ]; then
    OUTFILE=$SAMPLE_TEST_OUTPUT_DIR/bloom_filter.txt
    $BLOOM_APP > $OUTFILE
    diff -ZB $OUTFILE $SAMPLE_TEST_EXPECTED_DIR/bloom_filter.txt >/dev/null 2>&1
    status=$?
    if [ "$status" == "0" ]; then
        NUM_PASSED_BLOOM_TESTS=$((NUM_PASSED_BLOOM_TESTS + 1))
        echo "Passed Bloom Filter test"
    else
        echo "Failed Bloom Filter test"
    fi
fi

# ------------------------------
# Run Palindrome Tests
# ------------------------------
NUM_PALIN_TESTS=$(ls $SAMPLE_TEST_INPUT_DIR/palindrome*.txt | wc -l)
NUM_PASSED_PALIN_TESTS=0
if [ -f $PALIN_APP ]; then
    for test in $SAMPLE_TEST_INPUT_DIR/palindrome*.txt; do
        TESTNAME=$(basename $test)
        OUTFILE=$SAMPLE_TEST_OUTPUT_DIR/$TESTNAME
        $PALIN_APP < $test > $OUTFILE

        python3 verify_palindrome.py $test $OUTFILE $SAMPLE_TEST_EXPECTED_DIR/$TESTNAME
        status=$?
        if [ "$status" == "0" ]; then
            NUM_PASSED_PALIN_TESTS=$((NUM_PASSED_PALIN_TESTS + 1))
            echo "Passed Palindrome test $TESTNAME"
        else
            echo "Failed Palindrome test $TESTNAME"
        fi
    done
fi

# ------------------------------
# Run Firewall Tests
# ------------------------------
NUM_FIREWALL_TESTS=$(ls $SAMPLE_TEST_INPUT_DIR/firewall*.txt | wc -l)
NUM_PASSED_FIREWALL_TESTS=0
if [ -f $FIREWALL_APP ]; then
    for test in $SAMPLE_TEST_INPUT_DIR/firewall*.txt; do
        TESTNAME=$(basename $test)
        OUTFILE=$SAMPLE_TEST_OUTPUT_DIR/$TESTNAME
        $FIREWALL_APP < $test > $OUTFILE

        diff -ZB $OUTFILE $SAMPLE_TEST_EXPECTED_DIR/$TESTNAME >/dev/null 2>&1
        status=$?
        if [ "$status" == "0" ]; then
            NUM_PASSED_FIREWALL_TESTS=$((NUM_PASSED_FIREWALL_TESTS + 1))
            echo "Passed Firewall test $TESTNAME"
        else
            echo "Failed Firewall test $TESTNAME"
        fi
    done
fi

# ------------------------------
# Summary
# ------------------------------
echo
echo ==================================================
echo "Part 1: Hash Table"
echo "Passed $NUM_PASSED_HASH_TESTS / $NUM_HASH_TESTS tests"
echo ==================================================
echo "Part 2: Bloom Filter"
echo "Passed $NUM_PASSED_BLOOM_TESTS / $NUM_BLOOM_TESTS tests"
echo ==================================================
echo "Part 3: Palindrome Protocol"
echo "Passed $NUM_PASSED_PALIN_TESTS / $NUM_PALIN_TESTS tests"
echo ==================================================
echo "Part 4: Firewall"
echo "Passed $NUM_PASSED_FIREWALL_TESTS / $NUM_FIREWALL_TESTS tests"