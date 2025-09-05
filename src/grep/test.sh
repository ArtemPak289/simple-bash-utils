#!/bin/bash

GREP=./s21_grep
FILE1=../text.txt
FILE2=../text2.txt  
PATTERN_FILE=patterns.txt  

echo "Another" > $FILE2
echo "line" >> $FILE2
echo "Test pattern" >> $FILE2

echo "you" > $PATTERN_FILE
echo "Gurren" >> $PATTERN_FILE

# just grep
$GREP Hello $FILE1 > my_grep.txt
grep Hello $FILE1 > orig_grep.txt
diff -s my_grep.txt orig_grep.txt && echo "basic match"

# fuck register
$GREP -i hello $FILE1 > my_grep.txt
grep -i hello $FILE1 > orig_grep.txt
diff -s my_grep.txt orig_grep.txt && echo "-i works"

# reverse
$GREP -v Hello $FILE1 > my_grep.txt
grep -v Hello $FILE1 > orig_grep.txt
diff -s my_grep.txt orig_grep.txt && echo "-v works"

# count
$GREP -c Hello $FILE1 > my_grep.txt
grep -c Hello $FILE1 > orig_grep.txt
diff -s my_grep.txt orig_grep.txt && echo "-c works"

# number string
$GREP -n Hello $FILE1 > my_grep.txt
grep -n Hello $FILE1 > orig_grep.txt
diff -s my_grep.txt orig_grep.txt && echo "-n"

# file name
$GREP -l Hello $FILE1 $FILE2 > my_grep.txt
grep -l Hello $FILE1 $FILE2 > orig_grep.txt
diff -s my_grep.txt orig_grep.txt && echo "-l"

# no fille names in beginning
$GREP -h Hello $FILE1 $FILE2 > my_grep.txt
grep -h Hello $FILE1 $FILE2 > orig_grep.txt
diff -s my_grep.txt orig_grep.txt && echo "-h"

# without mistakes
$GREP -s Hello nofile.txt > my_grep.txt 2>/dev/null
grep -s Hello nofile.txt > orig_grep.txt 2>/dev/null
diff -s my_grep.txt orig_grep.txt && echo "-s"

# patterns from file
$GREP -f $PATTERN_FILE $FILE1 > my_grep.txt
grep -f $PATTERN_FILE $FILE1 > orig_grep.txt
diff -s my_grep.txt orig_grep.txt && echo "-f"

# only matches
$GREP -o Hello $FILE1 > my_grep.txt
grep -o Hello $FILE1 > orig_grep.txt
diff -s my_grep.txt orig_grep.txt && echo "-o"

# i and v
$GREP -iv hello $FILE1 > my_grep.txt
grep -iv hello $FILE1 > orig_grep.txt
diff -s my_grep.txt orig_grep.txt && echo "-iv"

# i and n
$GREP -in hello $FILE1 > my_grep.txt
grep -in hello $FILE1 > orig_grep.txt
diff -s my_grep.txt orig_grep.txt && echo "-in"

# v and n
$GREP -vn Hello $FILE1 > my_grep.txt
grep -vn Hello $FILE1 > orig_grep.txt
diff -s my_grep.txt orig_grep.txt && echo "-vn"

rm -f my_grep.txt orig_grep.txt $FILE2 $PATTERN_FILE