/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004baf9e gap_routine_004baf9e
 * Signature and identifiers may be inferred. Body: 004baf9e-004bb06e
 * Decompiler message: 
 */

void gap_routine_004baf9e(void)

{
  char *pcVar1;
  
  if (DAT_00648108 != 0) {
    CallDLL(DAT_006480fc * 0x8000 + *(int *)(DAT_00648108 + 0xc),0x8000,0x4000);
    *(uint *)(DAT_00648108 + 8) =
         *(uint *)(DAT_00648108 + 8) | 0x80000000U >> ((byte)DAT_006480fc & 0x1f);
    *(undefined4 *)(*(int *)(DAT_00648108 + 0x10) + 0xc4 + DAT_006480fc * 4) = 0;
    pcVar1 = (char *)(*(int *)(DAT_00648108 + 0x10) + 0x43);
    *pcVar1 = *pcVar1 + -1;
    if (*(char *)(*(int *)(DAT_00648108 + 0x10) + 0x43) == '\0') {
      *(uint *)(DAT_00648108 + 4) = *(uint *)(DAT_00648108 + 4) & 0xfffffffe;
    }
    if ((*(int *)(DAT_00648108 + 8) == -1) && (1 < DAT_0064810c)) {
      CallDLL(DAT_00648118,0,*(undefined4 *)(DAT_00648108 + 0x10));
      FUN_004b4dc0(DAT_00648108,DAT_00648108 + 0x14,
                   (DAT_0064810c * 0x14 - DAT_00648108) + -0x14 + DAT_00648110);
      DAT_0064810c = DAT_0064810c + -1;
    }
    DAT_00648108 = 0;
  }
  return;
}

