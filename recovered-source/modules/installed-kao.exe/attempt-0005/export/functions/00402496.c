/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402496 thunk_FUN_0045ac80
 * Signature and identifiers may be inferred. Body: 00402496-0040249a
 * Decompiler message: 
 */

void thunk_FUN_0045ac80(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = 0;
  iVar1 = *param_1;
  if (*(int *)(iVar1 + 8) != 0) {
    iVar2 = 0;
    do {
      if (((param_2 != 0) && (*(int *)(*(int *)(iVar1 + 0x10) + 0x10 + iVar2) != 0)) &&
         (iVar1 = *(int *)(param_1[7] + uVar3 * 4), -1 < iVar1)) {
        thunk_FUN_0049e950(iVar1,0);
      }
      uVar3 = uVar3 + 1;
      iVar2 = iVar2 + 0x1c;
      *(undefined4 *)(param_1[7] + -4 + uVar3 * 4) = 0xffffffff;
      iVar1 = *param_1;
    } while (uVar3 < *(uint *)(iVar1 + 8));
  }
  if (param_1[6] != 0) {
    thunk_FUN_0049e950(param_1[5],0);
  }
  param_1[6] = 0;
  return;
}

