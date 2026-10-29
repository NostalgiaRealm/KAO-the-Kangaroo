/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004021fd thunk_FUN_004a4770
 * Signature and identifiers may be inferred. Body: 004021fd-00402201
 * Decompiler message: 
 */

undefined4 thunk_FUN_004a4770(char *param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  
  uVar3 = 0;
  if (DAT_00627ef0 != 0) {
    puVar2 = &DAT_00623ef0;
    do {
      iVar1 = __strcmpi((char *)*puVar2,param_1);
      if (((iVar1 == 0) && (puVar2[1] == param_3)) && (puVar2[2] == param_2)) {
        return puVar2[3];
      }
      uVar3 = uVar3 + 1;
      puVar2 = puVar2 + 4;
    } while (uVar3 < DAT_00627ef0);
  }
  return 0;
}

