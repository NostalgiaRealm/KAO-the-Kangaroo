/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004020a4 reviewed_ilt_target_0045a5d0
 * Signature and identifiers may be inferred. Body: 004020a4-004020a8
 * Decompiler message: 
 */

void reviewed_ilt_target_0045a5d0(int param_1,int param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = 0;
  uVar1 = *(uint *)(param_1 + 8);
  if (uVar1 != 0) {
    iVar2 = *(int *)(param_1 + 0x10);
    while ((*(int *)(iVar2 + 0x18) != param_3 || (*(int *)(iVar2 + 0x14) != param_2))) {
      uVar3 = uVar3 + 1;
      iVar2 = iVar2 + 0x1c;
      if (uVar1 <= uVar3) {
        return;
      }
    }
    FUN_004b4dc0(iVar2,iVar2 + 0x1c,uVar1 * 0x1c + (uVar3 + 1) * -0x1c);
    *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + -1;
  }
  return;
}

