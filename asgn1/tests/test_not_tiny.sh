# :(
# 2 diff inputs
echo 3 > left.txt
echo 4 > right.txt
# Runs the program
./calc left.txt right.txt > out.txt 

# 513 is not very tiny, so the exit code should not be zero
if [ left.txt > 512 ]; then
    echo "TOO BIG" $?
    rm left.txt
    rm right.txt
    exit 1
fi



# Prints a message on success
echo "left inputs are tiny :3"

# Cleans up files created
rm out.txt
exit 0
