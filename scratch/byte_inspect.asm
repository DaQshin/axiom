cat > t.s <<'EOF'
.intel_syntax noprefix
mov eax, 42
ret
EOF
as t.s -o t.o
objdump -d -M intel t.o

