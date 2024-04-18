# Creates the example output
#test for if input is decimal arg1 == 3.14
echo "BAD INPUT" > expected.txt

# Runs the program
./calc 3.14 4 > output.txt 

#expect non-zero exit code
# Ensures exit code is Zero
if [ $? -ne 0 ]; then
    echo "invalid exit code" $?
    rm 3.4.txt
    rm out.txt
    exit 1
fi

# Ensures differences *are* found
diff 3.4.txt out.txt
if [ $? -eq 0 ]; then
    echo "Somehow, the output of 3+4 is 8!"
    rm 3.4.txt
    rm out.txt
    exit 1
fi



# Prints a message on success
echo "Test does not find that 3+4 = 8: PASS"

# Cleans up files created
rm 3.4.txt
rm out.txt
exit 0
