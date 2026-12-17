#include <stdio.h>
// Helper to print a 4-bit array from MSB (index 3) to LSB (index 0)
void print_bits(int bits[4]) {
    for (int i = 3; i >= 0; i--) {
        printf("%d", bits[i]);
    }
}
// Simplified 4-Bit ALU (No Carry, P, or G)
// Inputs: A[4], B[4], S[4] (16 operations), M (1 = Comparison/Logic, 0 = Arithmetic)
// Outputs: F[4], A_eq_B (1 if A == B)
void alu_4bit(int A[4], int B[4], int S[4], int M, int F[4], int *A_eq_B) {
    // Compute each bit slice independently (index 0 = LSB, index 3 = MSB)
    for (int i = 0; i < 4; i++) {
        int a = A[i];
        int b = B[i];
        // 1. Universal 16-Operation Selector (4-to-1 Multiplexer per bit)
        // S[0]..S[3] select which combination of (a, b) passes through
        int term0 = (!a && !b) && S[0];
        int term1 = (!a &&  b) && S[1];
        int term2 = ( a && !b) && S[2];
        int term3 = ( a &&  b) && S[3];
        int op_out = term0 || term1 || term2 || term3;
        // 2. Mode Control (M):
        // M = 1 (High) -> Comparison / Logic mode (passes op_out directly)
        // M = 0 (Low)  -> Arithmetic mode (inverts output for active-low arithmetic)
        F[i] = M ? op_out : !op_out;
    }
    // 3. Equality Comparison Flag (A == B)
    // True when every bit of A matches every bit of B
    *A_eq_B = (A[0] == B[0]) && (A[1] == B[1]) && (A[2] == B[2]) && (A[3] == B[3]);
}
int main() {
    // 4-bit inputs stored as {LSB, bit1, bit2, MSB}
    int A[4] = {0, 1, 0, 1}; // 1010 (10)
    int B[4] = {0, 1, 1, 0}; // 0110 (6)
    int F[4];
    int A_eq_B;
    // Example 1: Comparison Mode (M = 1), S = 0110 (A XOR B -> Bitwise difference)
    int S_xor[4] = {0, 1, 1, 0};
    alu_4bit(A, B, S_xor, 1, F, &A_eq_B);
    printf("CMP Mode (M=1, XOR) : F = "); print_bits(F); printf(" | A==B = %d\n", A_eq_B);
    // Example 2: Logic Mode (M = 1), S = 0001 (A AND B)
    int S_and[4] = {0, 0, 0, 1};
    alu_4bit(A, B, S_and, 1, F, &A_eq_B);
    printf("CMP Mode (M=1, AND) : F = "); print_bits(F); printf(" | A==B = %d\n", A_eq_B);
    // Example 3: Arithmetic Mode (M = 0), S = 0110 (A XNOR B)
    alu_4bit(A, B, S_xor, 0, F, &A_eq_B);
    printf("ARITH Mode (M=0)    : F = "); print_bits(F); printf(" | A==B = %d\n", A_eq_B);
    // Example 4: Equal Inputs Test (A = 6, B = 6)
    int X[4] = {0, 1, 1, 0};
    int Y[4] = {0, 1, 1, 0};
    alu_4bit(X, Y, S_xor, 1, F, &A_eq_B);
    printf("Equal Test (6 == 6) : F = "); print_bits(F); printf(" | A==B = %d\n", A_eq_B);

    return 0;
}
