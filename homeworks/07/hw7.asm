# Matrix addition
# C = A + B 

# =========================
#       DATA section       
# ========================= 
	.data
	.align 4

# --- variable a (3x4) --- 
a:
	.word 1, 2, 3, 4
	.word 4, 5, 6, 7
	.word 9, 1, 1, 2

# --- variable b (3x4) --- 
b:
	.word 9, 8, 7, 2
        .word 4, 5, 6, 8
	.word 1, 2, 3, 5

# --- variable c (3x4) --- 
c:
	.space 48


# =========================
#       TEXT section       
# ========================= 
	.text
	.global main
main:
        la x1, a # load address of array a, b, c
        la x2, b
        la x3, c
        addi x4, x0, 4 # increment
        addi x5, x0, 12 # limit
        add x9, x0, x0 # counter
loop:
        bge x9, x5, exit # if (x9 >= 12) goto exit;
        lw x6, 0(x1) # x6 = *a
        lw x7, 0(x2) # x7 = *b
        add x8, x6, x7 # x8 = x6 + x7
        sw x8, 0(x3) # *c = x8
        add x1, x1, x4 # a += 4
        add x2, x2, x4 # b+= 4
        add x3, x3, x4 # c+= 4
        addi x9, x9, 1 #x9 += 1
        j loop
exit:
	la x1, c
        nop

