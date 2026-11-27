; analyze.asm - Typing Speed and Accuracy Tester (Version 1)
; NASM, 64-bit Windows (MSYS2 UCRT64)
;
; int analyzeText(const char* original, const char* typed,
;                 int originalLength, int typedLength);
;
; Level 1: strict position matching.
; original[i] is compared only with typed[i].
; Returns the number of positions where the characters match.
;
; Arguments (Windows x64):
;   rcx = original text address    r8d = original length
;   rdx = typed text address       r9d = typed length
; Return value: eax

section .text

global analyzeText

analyzeText:
    mov r10, rcx            ; r10 = address of original text
    mov r11, rdx            ; r11 = address of typed text
    mov ecx, 0              ; ecx = index
    mov edx, 0              ; edx = correct count

    ; r8d = shorter of the two lengths
    cmp r8d, r9d
    jle compare_loop
    mov r8d, r9d

compare_loop:
    cmp ecx, r8d            ; index reached the length?
    jge finish

    mov al, [r10+rcx]       ; character from original
    cmp al, [r11+rcx]       ; compare with typed character
    jne next_char
    inc edx                 ; match found

next_char:
    inc ecx
    jmp compare_loop

finish:
    mov eax, edx            ; return correct count
    ret