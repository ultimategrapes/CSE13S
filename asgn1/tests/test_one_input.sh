
# Runs the program with just one parameter
./calc 3 > out.txt 

# we are expecting an error bcs there is only 1 input
# so it should return non-zero
if [ $? -eq  0 ]; then
    echo "NOT ENOUGH INPUT" $?
    rm out.txt
    exit 1
fi

# Prints a message on success
echo "calc detects one parameter and does not like it correctly"

# Cleans up files created
rm out.txt
exit 0
