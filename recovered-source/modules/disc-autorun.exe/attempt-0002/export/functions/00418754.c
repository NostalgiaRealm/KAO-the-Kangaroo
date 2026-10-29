/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00418754 FUN_00418754
 * Signature and identifiers may be inferred. Body: 00418754-00418789
 * Decompiler message: 
 */

void FUN_00418754(int param_1)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  int iVar3;
  
  iVar3 = 0xff;
  do {
    puVar1 = (undefined1 *)(param_1 + iVar3 * 4);
    puVar2 = (undefined1 *)(param_1 + iVar3 * 3);
    puVar1[2] = puVar2[2];
    puVar1[1] = puVar2[1];
    *puVar1 = *puVar2;
    puVar1[3] = 0;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  *(undefined1 *)(param_1 + 3) = 0;
  return;
}

