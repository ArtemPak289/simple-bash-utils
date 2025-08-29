#!/bin/bash

CAT=./s21_cat
FILE1=../text.txt

# just cat
$CAT $FILE1 > my_cat.txt
cat $FILE1 > orig_cat.txt
diff -s my_cat.txt orig_cat.txt && echo "no-flags"

# number non-blank
$CAT -b $FILE1 > my_cat.txt
cat -b $FILE1 > orig_cat.txt
diff -s my_cat.txt orig_cat.txt && echo "-b works"

# number all lines
$CAT -n $FILE1 > my_cat.txt
cat -n $FILE1 > orig_cat.txt
diff -s my_cat.txt orig_cat.txt && echo "-n works"

# squeeze blank
$CAT -s $FILE1 > my_cat.txt
cat -s $FILE1 > orig_cat.txt
diff -s my_cat.txt orig_cat.txt && echo "-s works"

# dollar at the end
$CAT -e $FILE1 > my_cat.txt
cat -e $FILE1 > orig_cat.txt
diff -s my_cat.txt orig_cat.txt && echo "-e works"

# tabs as ^I
$CAT -t $FILE1 > my_cat.txt
cat -t $FILE1 > orig_cat.txt
diff -s my_cat.txt orig_cat.txt && echo "-t works"

rm -f my_cat.txt orig_cat.txt