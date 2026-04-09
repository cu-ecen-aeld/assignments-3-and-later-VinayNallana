#!/bin/bash
rm -f test*.txt

for i in {1..10}; do
    ./writer "test$i.txt" "$((i%2))"
done

echo "Test files created:"
ls -l test*.txt | wc -l
echo "Contents of first few files:"
head -n 1 test1.txt test2.txt test3.txt
