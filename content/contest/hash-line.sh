# Prefix hashes: sh hash-line.sh hash-cpp.sh code.cpp
i=0
while IFS= read -r s || [ -n "$s" ]; do
  i=$((i+1))
  h=$(head -n "$i" "$2" | sh "$1") || exit 1
  printf '%.2s %s\n' "$h" "$s"
done < "$2"
