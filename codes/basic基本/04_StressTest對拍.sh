# bash run.sh, ac 和 wa 要先編譯好
set -e
for ((i=0;;i++))
do
    echo "$i"
    python3 gen.py > in
    ./ac < in > ac.out
    ./wa < in > wa.out
    diff ac.out wa.out || break
done