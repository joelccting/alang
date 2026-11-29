/* maxpool.s */

/* --- CODE --- */
	.section .text
	.global maxPool2x2
	.type maxPool2x2, %function

@ void maxPool2x2(
@   int input_matrix[][5], -> r0 
@   int number_of_rows,    -> r1
@   int number_of_columns, -> r2
@   int result_matrix[])   -> r3
@ );
maxPool2x2:
    input_matrix .req r0
    m_sz .req r1
    n_sz .req r2
    result_matrix .req r3
	m .req r4
	n .req r5
	i .req r6
	j .req r7
	min_m .req r8
	min_n .req r9
	tmp .req r10

	MOV ip, sp
	PUSH {r4-r10, fp, ip, lr, pc}
	SUB fp, ip, #4

	MOV m, #0	@ m = 0
	MOV n, #0 	@ n = 0

loopm:
	CMP m, m_sz	
	BGE exit	@ if m >= m_sz exit loopm

loopn:
	CMP n, n_sz
	BGE loopn_end	@ if n >= n_sz jump to loopn_end

	STMFD sp!, {r0-r3} 
	MOV r0, n	
	BL min
	MOV min_n, r0 	@ min_n = min(n + 2, 5);
	LDMFD sp!, {r0-r3}

	STMFD sp!, {r0-r3} 
	MOV r0, m	
	BL min
	MOV min_m, r0 	@ min_m = min(m + 2,5);
	LDMFD sp!, {r0-r3}
	
	MOV tmp, #0	@ tmp = 0;
	
	MOV i, n	@ i = n
	MOV j, m	@ j = m
loopi:	
	CMP i, min_n	@ if i >= min(n + 2, 5)
	BGE loopi_exit	@ goto loop2_exit

loopj:
	CMP j, min_m	@ if j >= min(m + 2, 5)
	MOVGE j, m	@ j = m;
	ADDGE i, i, #1	@ i = i + 1;
	BGE loopi	@ goto loopi

	ADD r12, i, i, LSL #2 	@ r12 = i * 5
	ADD r12, r12, j 		@ r2 += j
	LDR r12, [input_matrix, r12, LSL #2] @ r12 = input_matrix[i][j]
	CMP r12, tmp		@ if (input_matrix[i][j] > tmp)
	MOVGT tmp, r12		@ tmp = input_matrix[i][j]

	ADD j, j, #1
	B loopj

loopi_exit:
	MOV r12, n, LSR #1 	@ r12 = n / 2;
	ADD r12, r12, r12, LSL #1 	@ r12 = r12 * 3;
	ADD r12, r12, m, LSR #1 	@ r12 += m / 2;
	STR tmp, [result_matrix, r12, LSL #2]@ result_matrix[result_matrix + r12 * 4] = tmp

	ADD n, n, #2	@ n += 2;
	B loopn

loopn_end:
	MOV n, #0	@ if n >= 5 do n = 0;
	ADD m, m, #2	@ m += 2;
	B loopm 
	
exit:
	SUB sp, fp, #40	
	LDMFD sp, {r4-r10, fp, sp, lr}
	BX lr
    
    .unreq input_matrix
    .unreq m_sz
    .unreq n_sz
    .unreq result_matrix
	.unreq m
	.unreq n
	.unreq i
	.unreq j
	.unreq min_m
	.unreq min_n
	.unreq tmp

/* function: find minimum. r0 = min(r0 + 2, 5) */
    .type min, %function
min:
	ADD r0, r0, #2
	CMP r0, #5
	MOVGE r0, #5
	MOV pc, lr

    .end
