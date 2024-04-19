# Creates the example output
echo "BAD INPUT"  > expected.txt

# Runs the program
./calc 4 3.14 > out.txt 

# Ensures exit code is Zero
if [ $? -eq 0 ]; then
    echo "invalid exit code" $?
    rm out.txt
    rm expected.txt
    exit 1
fi

# Ensures differences *are* found
diff expected.txt out.txt
if [ $? -ne 0 ]; then
    echo "Somehow, the output of 3+4 is 8!"
    rm 3.4.txt
    rm 7.txt
    exit 1
fi

# Prints a message on success
echo "Test does not find that 3+4 = 8: PASS"

# Cleans up files created
rm out.txt
rm expected.txt
exit 0
