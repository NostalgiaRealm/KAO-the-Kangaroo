/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401d89 thunk_FUN_00432cd0
 * Signature and identifiers may be inferred. Body: 00401d89-00401d8d
 * Decompiler message: 
 */

void thunk_FUN_00432cd0(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 *puVar4;
  uint uVar5;
  uint *puVar6;
  
  uVar5 = 0;
  if (DAT_0053eb78 != 0) {
    puVar6 = (uint *)(DAT_0052620c + 0x4c);
    puVar4 = &DAT_0052b304;
    do {
      iVar1 = thunk_FUN_0043c500(*puVar4,puVar6[2]);
      iVar2 = thunk_FUN_0043c500(*puVar4,puVar6[3]);
      uVar3 = puVar6[4];
      puVar6[4] = uVar3 + 1;
      if (uVar3 + 1 < puVar6[5]) {
        if (puVar6[4] == 4) {
          uVar3 = puVar6[1] + 1;
          *puVar6 = *puVar6 + 1;
          goto LAB_00432d46;
        }
      }
      else {
        puVar6[4] = 0;
        *puVar6 = *puVar6 + 4;
        uVar3 = puVar6[1] + 4;
LAB_00432d46:
        puVar6[1] = uVar3;
      }
      if ((uint)(iVar1 * 4) <= *puVar6) {
        *puVar6 = *puVar6 + iVar1 * -4;
      }
      if ((uint)(iVar2 * 4) <= puVar6[1]) {
        puVar6[1] = puVar6[1] + iVar2 * -4;
      }
      puVar6 = puVar6 + 0x1f;
      puVar4 = puVar4 + 100;
      uVar5 = uVar5 + 1;
    } while (uVar5 < DAT_0053eb78);
  }
  return;
}

