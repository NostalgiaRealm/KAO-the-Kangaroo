/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004024a0 reviewed_ilt_target_0044cf00
 * Signature and identifiers may be inferred. Body: 004024a0-004024a4
 * Decompiler message: 
 */

void reviewed_ilt_target_0044cf00(char *param_1)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  char *pcVar5;
  char *pcVar6;
  
  if (DAT_00557d38 == 0) {
    iVar2 = thunk_FUN_0041b7a0();
    if (iVar2 == 0) {
      uVar3 = 0xffffffff;
      do {
        pcVar5 = param_1;
        if (uVar3 == 0) break;
        uVar3 = uVar3 - 1;
        pcVar5 = param_1 + 1;
        cVar1 = *param_1;
        param_1 = pcVar5;
      } while (cVar1 != '\0');
      uVar3 = ~uVar3;
      pcVar5 = pcVar5 + -uVar3;
      pcVar6 = &DAT_00557d08;
      for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
        *(undefined4 *)pcVar6 = *(undefined4 *)pcVar5;
        pcVar5 = pcVar5 + 4;
        pcVar6 = pcVar6 + 4;
      }
      for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
        *pcVar6 = *pcVar5;
        pcVar5 = pcVar5 + 1;
        pcVar6 = pcVar6 + 1;
      }
      DAT_00557d38 = 0xc;
      DAT_005581b0 = 0x7d;
      thunk_FUN_0046d750(0x1f);
      if (DAT_0055a0c8 != 0) {
        thunk_FUN_00457b10(0x7d,0);
      }
    }
  }
  return;
}

