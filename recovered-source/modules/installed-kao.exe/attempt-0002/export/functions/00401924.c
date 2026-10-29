/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401924 thunk_FUN_004a3e30
 * Signature and identifiers may be inferred. Body: 00401924-00401928
 * Decompiler message: 
 */

void thunk_FUN_004a3e30(int param_1,int param_2)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  
  *(undefined4 *)(&DAT_0061a410 + param_1 * 4) = *(undefined4 *)(&DAT_0061a410 + param_2 * 4);
  iVar3 = *(int *)(&DAT_0061a410 + param_2 * 4);
  if (0 < iVar3) {
    puVar2 = (undefined4 *)(&DAT_005f6414 + param_1 * 0x24);
    puVar1 = (undefined4 *)(&DAT_005f6414 + param_2 * 0x24);
    do {
      puVar2[-1] = puVar1[-1];
      *puVar2 = *puVar1;
      puVar2[1] = puVar1[1];
      puVar2 = puVar2 + 0x240;
      iVar3 = iVar3 + -1;
      puVar1 = puVar1 + 0x240;
    } while (iVar3 != 0);
  }
  thunk_FUN_004a3260(&DAT_005f6410,*(undefined4 *)(&DAT_0061a410 + param_1 * 4),param_1);
  return;
}

